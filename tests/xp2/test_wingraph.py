import unittest
from types import SimpleNamespace
from wingraph import Graph, compare, weight, accepted


class GraphTest(unittest.TestCase):
    def test_same_neighbors_can_tie(self):
        feature = ('in',42,0)
        for a,b in [({1},{2,3}),({1,2},{3})]:
            self.assertFalse(list(compare({feature:a},{feature:b})))

    def test_one_shared_call_is_weak(self):
        k = ('out',10,0)
        fit, = compare({k:{1}},{k:{2}})
        self.assertEqual(fit.score,1)
        self.assertFalse(accepted(fit))

    def test_direction_and_rare_targets(self):
        self.assertGreater(weight(('out',1,0),2),weight(('out',2,0),50))
        self.assertFalse(list(compare({('in',3,0):{1}},{('out',3,0):{1}})))

    def test_adjacent_siblings_distinguish_singles(self):
        before = ('before',42,14)
        after = ('after',42,15)
        source = ('in',42,0)
        fit, = compare({source:{1},before:{1},after:{1}},
                       {source:{2,3},before:{2},after:{2}})
        self.assertEqual((fit.new,fit.shared,fit.context),(2,1,2))
        self.assertTrue(accepted(fit))

    def test_duplicate_calls_contribute_once(self):
        graph = SimpleNamespace(events={3:[(4,'call',2),(9,'call',2)]})
        groups = Graph.profile(graph,{3:33,2:22})
        self.assertEqual(groups,{('in',33,0):{2},('out',22,0):{3}})


if __name__=='__main__':
    unittest.main()
