import unittest

from dispatch_audit import classify, sample_status


class DispatchAudit(unittest.TestCase):
    def test_duplicate_targets_and_filters(self):
        edges = [dict(target="a", selection="base-or-cache"), dict(target="a", selection="compatible"),
                 dict(target="b", selection="inactive"), dict(target="c", selection="configured")]
        self.assertEqual(classify(edges, {"c"}), ("single", {"a", "b", "c"}, {"a"}))
        self.assertEqual(classify(edges, set())[0], "multiple")
        self.assertEqual(classify(edges, {"a", "c"})[0], "boundary-filtered")
        self.assertEqual(classify(edges[:1], set())[0], "class-filtered")
        self.assertEqual(classify([], set())[0], "no-candidate")

    def test_sample_with_tail_cycle(self):
        jumps = {"a": {"thunk"}, "thunk": {"a", "b", "c"}}
        def evidence(child):
            return sample_status(child, {"a", "b"}, {"a"}, jumps)
        self.assertEqual(evidence("a"), "retained")
        self.assertEqual(evidence("b"), "filtered")
        self.assertEqual(evidence("c"), "possible-tail")
        self.assertEqual(evidence("d"), "different-child")
        self.assertEqual(sample_status("c", set(), set(), jumps), "no-candidate")


if __name__ == "__main__":
    unittest.main()
