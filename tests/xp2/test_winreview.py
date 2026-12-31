from types import SimpleNamespace
import unittest

from winreview import record_review_correction
from winreview_audit import validate_reviewed_pairs


class ReviewCorrectionTests(unittest.TestCase):
    def setUp(self):
        self.review = SimpleNamespace(
            original={0x10: ('estimate', '', 'old estimate'),
                      0x20: ('unnamed', '', '')},
            unknown={0x20},
            revised={},
        )
        self.changes = []

    def test_estimate_and_primary_proof_for_unnamed_are_accepted(self):
        record_review_correction(self.review, 0x10, 'A::First', 'independent proof', self.changes)
        record_review_correction(self.review, 0x20, 'A::Second', 'independent proof', self.changes)
        self.assertEqual(self.review.revised, {0x10: 'A::First', 0x20: 'A::Second'})
        self.assertEqual(len(self.changes), 2)

    def test_known_different_identity_is_rejected(self):
        self.review.original[0x30] = ('direct', '', 'A::Other')
        self.review.unknown.add(0x30)
        with self.assertRaises(ValueError):
            record_review_correction(self.review, 0x30, 'A::Second', 'proof', self.changes)

    def test_repeated_correction_is_rejected(self):
        record_review_correction(self.review, 0x10, 'A::First', 'proof', self.changes)
        with self.assertRaises(ValueError):
            record_review_correction(self.review, 0x10, 'A::Second', 'proof', self.changes)

    def test_unnamed_outside_in_scope_unknown_set_is_rejected(self):
        self.review.original[0x40] = ('unnamed', '', '')
        with self.assertRaises(ValueError):
            record_review_correction(self.review, 0x40, 'A::Other', 'proof', self.changes)


class ReviewedPairTests(unittest.TestCase):
    def setUp(self):
        self.path = 'Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Arguments_ScaleByGameSpeed.cpp'
        self.mapping = {'0x10': ('label', 'manual review', '', 12)}
        self.raw_first = '?First@A@@'
        self.raw_second = '?Second@B@@'
        self.current = {'?First': {self.raw_first}, '?Second': {self.raw_second}}
        self.old = {}
        self.aliases = {self.raw_first: {'0x10'}, self.raw_second: {'0x10'}}

    def test_distinct_folded_aliases_are_both_retained(self):
        rows = [('0x10', 'A::First', self.path, 'first witness'),
                ('0x10', 'B::Second', self.path, 'second witness')]
        audited = validate_reviewed_pairs(rows, self.mapping, self.aliases,
                                          self.current, self.old, {})
        self.assertEqual([row[1] for row in audited], ['A::First', 'B::Second'])
        self.assertEqual([row[4] for row in audited], [self.raw_first, self.raw_second])

    def test_duplicate_pair_is_rejected(self):
        rows = [('0x10', 'A::First', self.path, 'witness'),
                ('0x10', 'A::First', self.path, 'witness')]
        with self.assertRaisesRegex(ValueError, 'duplicate reviewed pair'):
            validate_reviewed_pairs(rows, self.mapping, self.aliases,
                                    self.current, self.old, {})

    def test_known_address_with_wrong_label_is_rejected(self):
        rows = [('0x10', 'A::Other', self.path, 'witness')]
        with self.assertRaisesRegex(ValueError, 'no exported alias'):
            validate_reviewed_pairs(rows, self.mapping, self.aliases,
                                    self.current, self.old, {})

    def test_original_image_symbol_can_identify_missing_compiled_source(self):
        rows = [('0x10', 'A::First', self.path, 'original symbol evidence')]
        audited = validate_reviewed_pairs(rows, self.mapping, {}, {}, {}, {},
                                          {self.raw_first: {0x10}})
        self.assertEqual(audited[0][4], self.raw_first)
        self.assertEqual(audited[0][5], 'original symbol')

    def test_descriptive_label_requires_an_exported_target_label(self):
        rows = [('0x10', 'initialize A::global', self.path, 'reference witness')]
        audited = validate_reviewed_pairs(rows, self.mapping, self.aliases,
                                          self.current, self.old, {})
        self.assertEqual(audited[0][5], 'descriptive label')
        with self.assertRaisesRegex(ValueError, 'no exported target label'):
            validate_reviewed_pairs(rows, self.mapping, {}, self.current, self.old, {})


if __name__ == '__main__':
    unittest.main()
