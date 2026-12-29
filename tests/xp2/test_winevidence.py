import struct
from types import SimpleNamespace
import unittest

from winevidence import Body, Evidence, Reference, other_copy, walk


def match(*items):
    return Body('instructions match', refs=tuple(
        Reference(i+1, name, address, op, 'observed')
        for i, (op, name, address) in enumerate(items)))


def run_graph(bodies, seeds):
    return walk(SimpleNamespace(direct=seeds, compare=lambda n, a: bodies.get((n, a), Body('different'))))


class EvidenceTests(unittest.TestCase):
    def test_uniqueness_checks_all_fixed_bytes_and_unaligned_copies(self):
        data = b'ABCD1111z' + b'ABCD2222y' + b'xABCD3333z'
        self.assertEqual(other_copy(data, 0, len(data), 0, 9, [4]), 19)
        self.assertIsNone(other_copy(data, 0, len(data)-1, 0, 9, [4]))
        self.assertIsNone(other_copy(data, 0, len(data), 0, 9, []))
        self.assertEqual(other_copy(data, 0, len(data), 19, 9, [4]), 0)

    def test_calls_and_tail_jumps_but_no_data_or_indirect_calls(self):
        graph = {('root', 20): match(('call', 'a', 60), ('address', 'ptr', 80)),
                 ('a', 60): match(('jmp', 'b', 100)),
                 ('b', 100): Body('different')}
        paths, bodies, blocked = run_graph(graph, {'root': {20}})
        self.assertEqual(set(paths), set(graph))
        self.assertEqual(paths['b', 100], (2, 'a', 60, 60))
        self.assertFalse(bodies['b', 100].usable)
        self.assertFalse(blocked)

    def test_late_conflict_retracts_descendants(self):
        graph = {('root', 20): match(('call', 'a', 40), ('call', 'b', 100)),
                 ('a', 40): match(('call', 'child', 60)),
                 ('b', 100): match(('call', 'c', 120)),
                 ('c', 120): match(('call', 'a', 80))}
        paths, _, blocked = run_graph(graph, {'root': {20}})
        self.assertEqual(blocked, {'a'})
        self.assertEqual(set(paths), {('root', 20), ('b', 100), ('c', 120)})

    def test_conflicting_reference_prevents_further_calls(self):
        graph = {('root', 20): Body('instructions match', refs=(
            Reference(1, 'a', 100, 'call', 'observed'),
            Reference(6, 'literal', 130, 'address', 'conflict')))}
        paths, _, _ = run_graph(graph, {'root': {20}})
        self.assertEqual(set(paths), {('root', 20)})

    def test_shared_addresses_and_cycles(self):
        graph = {('root', 20): match(('call', 'a', 100), ('call', 'b', 100)),
                 ('a', 100): match(('call', 'c', 120)),
                 ('c', 120): match(('call', 'a', 100))}
        paths, _, blocked = run_graph(graph, {'root': {20}})
        self.assertFalse(blocked)
        self.assertEqual(len(paths), 4)
        self.assertEqual(paths['a', 100][0], 1)

    def test_operand_must_match_disassembly_and_have_no_addend(self):
        ev = Evidence.__new__(Evidence)
        ev.begin, ev.end, ev.ends, ev.tls = 16, 192, {}, None
        ev.fixed = {}
        ev.literals = {'a.obj': {}}
        image = bytearray([0xcc]*256)
        image[32:38] = b'\xe8' + struct.pack('<i', 80-37) + b'\xc3'
        ev.image = bytes(image)
        for addend, decoded, kind in [(0, ('call', 80), 'call'), (0, ('call', 96), 'address'),
                                      (0, None, 'address'), (4, ('call', 80), 'address')]:
            code = b'\xe8' + struct.pack('<i', addend) + b'\xc3'
            ev.funcs = {'f': {(code, ((1, 4, 'g', 0, False),)): 'a.obj'}}
            ev.calls = {32: decoded}
            self.assertEqual(ev.compare('f', 32).refs[0].kind, kind)
        ev.funcs = {'f': {(b'\xc3', ()): 'a.obj'}}
        self.assertEqual(ev.compare('f', 32).status, 'different')


if __name__ == '__main__':
    unittest.main()
