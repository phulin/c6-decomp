from types import SimpleNamespace
import unittest

import wincross as cross
import winnames as names


def binary(rows):
    bodies = {a:((label,()),tuple((5*i,'call',t) for i,t in enumerate(targets)),fixed)
              for a,label,fixed,targets in rows}
    addresses = sorted(bodies)
    groups = {}
    for a,(key,_,_) in bodies.items():
        groups.setdefault(key,[]).append(a)
    return SimpleNamespace(bodies=bodies,starts=addresses+[addresses[-1]+32],
        by_pattern=groups, index={a:i for i,a in enumerate(addresses)},unwind={},imports={})


class CrossTests(unittest.TestCase):
    def test_changed_callee_does_not_propagate(self):
        x = binary([(0,'A',20,[32]),(32,'B',14,[64]),(64,'C',8,[96]),(96,'end',6,[])])
        y = binary([(0,'A',20,[32]),(32,'B',14,[64]),(64,'changed',8,[96]),(96,'end',6,[])])
        pairs,_,_ = cross.follow(x,y)
        self.assertEqual(pairs,{(0,0):('body',0),(32,32):('call and body',1),(64,64):('call',2)})

    def test_split_is_not_a_name(self):
        x = binary([(0,'A',24,[64]),(32,'B',24,[64]),(64,'C',12,[96]),(96,'D',6,[])])
        y = binary([(0,'A',24,[64]),(32,'B',24,[96]),(64,'C',12,[96]),(96,'D',6,[])])
        pairs,edges,bad = cross.follow(x,y)
        self.assertEqual(set(pairs),{(0,0),(32,32)})
        self.assertEqual(len(edges),2)
        # The child also collides with the second destination before pruning.
        self.assertEqual(bad,{(64,64),(64,96),(96,96)})

    def test_repeated_bodies_do_not_seed(self):
        x = binary([(0,'A',24,[]),(32,'A',24,[])])
        self.assertFalse(cross.distinctive_pairs(x,x))

    def test_scope(self):
        for n,o in [('?Foo@AI@GameCore@@','A.obj'),('Foo','WorldBuilder_Map.obj'),
                    ('?FooForUI@','X.obj'),('Foo','GlobalAi.obj')]:
            self.assertFalse(cross.eligible(n,o,{'GlobalAi.obj'},set()))
        self.assertFalse(names.Recovery.eligible(
            SimpleNamespace(omit=set(),excluded=set()),'?GetTargetsForUI@Resolution@@'))

if __name__=='__main__':
    unittest.main()
