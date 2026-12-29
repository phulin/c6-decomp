"""Check regional alignment against all possible paths for small inputs."""
from itertools import product
import unittest

from winregions import align, costs, increasing, owner, regional


def paths(xs,ys,flex,i=0,j=0):
    gap = 6 if flex else 5
    if i==len(xs) or j==len(ys):
        yield (len(xs)-i+len(ys)-j)*gap,set()
        return
    for delta in ((1,0),(0,1),(1,1)):
        for cost,pairs in paths(xs,ys,flex,i+delta[0],j+delta[1]):
            if delta==(1,1):
                yield cost+costs(xs[i],ys[j],flex),pairs|{(i,j)}
            else:
                yield cost+gap,pairs


class RegionTests(unittest.TestCase):
    def test_margins(self):
        for flex in (False,True):
            for xs in product((16,32),repeat=3):
                for ys in product((16,32,48),repeat=3):
                    all_paths = list(paths(xs,ys,flex))
                    best,example = min(all_paths,key=lambda row:row[0])
                    forced = {}
                    for pair in example:
                        other = min(c for c,pairs in all_paths if pair not in pairs)
                        if other>best:
                            forced[pair] = other-best
                    self.assertEqual({(i,j):m for i,j,m in align(xs,ys,flex)},forced)

    def test_insert_and_ambiguous_repeat(self):
        old = [40,16,48,80,112,24]
        new = [40,16,48,48,80,112,24]
        pairs = [(x,y) for x,y,*_ in regional(old,new,{0:0,5:6})]
        self.assertEqual(pairs,[(1,1),(3,4),(4,5)])

    def test_inverted_anchors(self):
        self.assertEqual(increasing([(0,3),(1,8),(2,4),(3,5)]),[(0,3),(2,4),(3,5)])
        self.assertEqual(increasing([]),[])

    def test_owner_requires_both_sides(self):
        x = [1,2,6,7]
        self.assertEqual(owner(5,[(i,'a') for i in x],x),('a',1,7))
        self.assertIsNone(owner(5,list(zip(x,'aaba')),x))
        self.assertIsNone(owner(9,[(i,'a') for i in x],x))


if __name__=='__main__':
    unittest.main()
