import struct
import unittest

from wininterpolate import Brackets, choose
from winreplay import bind


class InterpolationTests(unittest.TestCase):
    def test_skip_all_aliases_of_hidden_position(self):
        b = Brackets([(1,1,'a'),(2,6,'a'),(2,7,'b'),(3,3,'a')],list(range(0,80,10)))
        self.assertEqual(b.guess(2), (20,10,30,2,2,'a','a'))
        self.assertIsNone(b.guess(1))
        self.assertIsNone(b.guess(3))

    def test_never_resolve_by_stretched_window_or_map_alone(self):
        g = {'map sizes':30, 'within stretched':30}
        self.assertIsNone(choose(g,(),False)[0])
        g['within object'] = 30
        self.assertEqual(choose(g,(),False)[0], 30)
        self.assertIsNone(choose(g,(),True)[0])

    def test_disagreement(self):
        self.assertIsNone(choose({'call':5,'one pattern':7},(7,),False)[0])
        self.assertIsNone(choose({'map sizes':5,'compiled order':7},(5,7),False)[0])

    def test_prediction_preserves_linker_bias_and_addend(self):
        for k in (3,4,5,6,7,8,9,11):
            name = '_Init_thread_epoch' if k == 11 else 'target'
            row = [(1,k,name,0,False)]
            c = b'\xff'+struct.pack('<i',-3)
            self.assertIsNone(bind(c,row,100,200,{}))
            b = 0 if k == 3 else 200 if k == 11 else 101+k
            self.assertEqual(bind(c,row,100,200,{name:300}),b'\xff'+struct.pack('<i',297-b))

    def test_no_unrecognized_or_truncated_fixups(self):
        self.assertIsNone(bind(bytes(4),[(0,1,'x',0,False)],32,0,{'x':64}))
        self.assertIsNone(bind(bytes(4),[(0,4,'x',0,False)],32,0,{'x':2**32}))
        self.assertEqual(bind(bytes(4),[(0,4,'$L',2,True)],32,0,{}),struct.pack('<i',-2))


if __name__ == '__main__':
    unittest.main()
