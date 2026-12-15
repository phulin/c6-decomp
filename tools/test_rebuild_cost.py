"""Run with python3 -B tools/test_rebuild_cost.py."""
from collections import Counter
import unittest

from rebuild_cost import compilations, fanout, group, leads


class RebuildCost(unittest.TestCase):
    def test_window_and_repeats_across_ninja_runs(self):
        lib = "CMakeFiles/c6.dir/Unity/unity_1_cxx.cxx.o"
        test = "CMakeFiles/check_city.dir/tests/City.cpp.o"
        log = [
            "# ninja log v5",
            f"0\t5\t9999999999\t{lib}\ta",
            f"5\t30\t10000000000\t{lib}\tb",
            "30\t40\t10010000000\tlibc6.a\tc",
            f"1\t10\t11000000000\t{lib}\td",
            f"10\t50\t12000000000\t{test}\te",
        ]
        steps = list(compilations(log, 10))
        self.assertEqual(steps, [(25, lib), (9, lib), (40, test)])
        self.assertEqual([group(obj) for _, obj in steps], ["library", "library", "tests"])

    def test_widely_refreshed_headers_do_not_hide_changes(self):
        counts = Counter({"a": 418, "b": 391, "c": 380, "edited": 28, "new": 5})
        different, refreshed = leads(counts, {"edited", "new"})
        self.assertEqual(different[1], [("edited", 28), ("new", 5)])
        self.assertEqual(refreshed[1], [("a", 418), ("b", 391)])
        self.assertEqual(list(leads(counts, None)), [("touched", counts.most_common(3))])

    def test_only_touched_headers_of_selected_objects(self):
        deps = """a.o: #deps 2, deps mtime 100 (VALID)
    /include/A.hpp
    /include/B.hpp

b.o: #deps 1, deps mtime 101 (VALID)
    /include/A.hpp
"""
        self.assertEqual(fanout(deps.splitlines(), {"a.o"}, {"/include/A.hpp"}),
                         {"/include/A.hpp": 1})


if __name__ == "__main__":
    unittest.main()
