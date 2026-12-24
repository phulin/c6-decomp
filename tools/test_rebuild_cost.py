"""Run with python3 -B tools/test_rebuild_cost.py."""
from collections import Counter
import os
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

import rebuild_cost
from rebuild_cost import (changed_paths, checkout_context, compilations,
                          dependency_data, group, last_compile_windows, leads,
                          overlap_counts, potential_stale_objects)


class RebuildCost(unittest.TestCase):
    def test_window_and_repeats_across_ninja_runs(self):
        lib = "reconstruction/batch_1.o"
        test = "reconstruction/tests/bin/GameCore/City/Growth.o"
        log = [
            "# ninja log v5",
            f"0\t5\t9999999999\t{lib}\ta",
            f"5\t30\t10000000000\t{lib}\tb",
            "30\t40\t10010000000\tlibxp2.a\tc",
            f"1\t10\t11000000000\t{lib}\td",
            f"10\t50\t12000000000\t{test}\te",
        ]
        steps = list(compilations(log, 10))
        self.assertEqual(steps, [(25, lib), (9, lib), (40, test)])
        self.assertEqual([group(obj) for _, obj in steps], ["library", "library", "tests"])

    def test_support_objects_are_excluded_from_library_costs(self):
        self.assertEqual(group("reconstruction/test_support/Data/TypedVariant.o"), "tests")
        self.assertEqual(group("reconstruction/src/Data/TypedVariant.o"), "library")

    def test_mid_compile_header_changes_are_flagged_until_object_rebuilds(self):
        obj = "CMakeFiles/c6.dir/Game/Instance.cpp.o"
        log = [f"1000\t1100\t1100000000\t{obj}\tfirst",
               f"100\t150\t1300000000\t{obj}\tsecond"]
        with tempfile.TemporaryDirectory(dir=rebuild_cost.ROOT) as directory:
            root = Path(directory)
            headers = ("include/Founding.hpp", "include/NameManager.hpp")
            untracked = "include/Generated.hpp"
            paths = headers + (untracked,)
            mtimes = dict(zip(paths, (1_050_000_000, 1_060_000_000,
                                      1_070_000_000)))
            for path, mtime_ns in mtimes.items():
                file = root / path
                file.parent.mkdir(parents=True, exist_ok=True)
                file.touch()
                os.utime(file, ns=(mtime_ns, mtime_ns))
            with patch.object(rebuild_cost, "ROOT", root):
                windows = last_compile_windows(log[:1], 1)
                self.assertEqual(windows[obj], (1_000_000_000, 1_100_000_000))
                self.assertEqual(last_compile_windows(list(reversed(log)), 1)[obj],
                                 (1_250_000_000, 1_300_000_000))
                stale = potential_stale_objects(
                    log[:1], 1, {obj: set(paths)}, set(headers), mtimes)
                self.assertEqual({(item[0], item[1]) for item in stale},
                                 {(obj, path) for path in headers})

                # A faster Ninja invocation may have a lower end_ms.
                self.assertEqual(
                    potential_stale_objects(
                        log, 1, {obj: set(paths)}, set(headers), mtimes),
                    [])

    def test_widely_refreshed_headers_do_not_hide_changes(self):
        counts = Counter({"a": 418, "b": 391, "c": 380, "edited": 28, "new": 5})
        different, refreshed = leads(counts, {"edited", "new"})
        self.assertEqual(different[1], [("edited", 28), ("new", 5)])
        self.assertEqual(refreshed[1], [("a", 418), ("b", 391)])
        self.assertEqual(list(leads(counts, None)), [("touched", counts.most_common(3))])

    def test_dependencies_include_direct_unity_and_header_paths(self):
        lines = """a.o: #deps 4, deps mtime 100 (VALID)
    /repo/src/Unity/unity_0.cxx
    /repo/include/A.hpp
    ../../src/Direct.cpp
    /outside/generated.hpp

b.o: #deps 1, deps mtime 101 (VALID)
    /repo/src/other.cpp
""".splitlines()
        with patch.object(rebuild_cost, "ROOT", Path("/repo")), \
             patch.object(rebuild_cost, "BUILD", Path("/repo/target/cpp")):
            dependencies, fanout = dependency_data(
                lines, {"a.o"}, {"include/A.hpp"})
        self.assertEqual(dependencies, {
            "a.o": {"src/Unity/unity_0.cxx", "include/A.hpp", "src/Direct.cpp"}})
        self.assertEqual(fanout, {"include/A.hpp": 1})

    def test_dependency_report_uses_only_a_private_snapshot(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            build = root / "build"
            build.mkdir()
            (root / "input.h").touch()
            manifest = build / "build.ninja"
            manifest.write_text("""rule record
  command = touch $out && echo $out: $in > record.d
  depfile = record.d
  deps = gcc
build some$ file.o: record ../input.h
""")
            subprocess.run(["ninja"], cwd=build, check=True, capture_output=True)
            # A live tree may be mid-regeneration. The report should neither
            # load its manifest nor give Ninja its logs for repair.
            manifest.write_text("invalid manifest")
            deps = build / ".ninja_deps"
            original = deps.read_bytes()
            with patch.object(rebuild_cost, "ROOT", root), \
                 patch.object(rebuild_cost, "BUILD", build):
                dependencies, fanout = rebuild_cost.dependency_fanout(
                    {"some file.o", "missing.o"}, {"input.h"})
            self.assertEqual(dependencies, {"some file.o": {"input.h"}})
            self.assertEqual(fanout, {"input.h": 1})
            self.assertEqual(deps.read_bytes(), original)

    def test_missing_dependency_log_has_no_records(self):
        with tempfile.TemporaryDirectory() as directory, \
             patch.object(rebuild_cost, "BUILD", Path(directory)):
            self.assertEqual(rebuild_cost.dependency_fanout({"a.o"}, set()), ({}, {}))

    def test_overlap_counts_are_per_distinct_object(self):
        objects = {"inherited.o", "worker.o", "both.o", "neither.o"}
        dependencies = {
            "inherited.o": {"src/inherited.cpp", "include/shared.hpp"},
            "worker.o": {"src/worker.cpp"},
            "both.o": {"src/inherited.cpp", "src/worker.cpp"},
            "neither.o": {"src/untouched.cpp"},
        }
        result = overlap_counts(
            objects, dependencies, {"src/inherited.cpp", "include/shared.hpp"},
            {"src/worker.cpp"})
        self.assertEqual(result, {"inherited only": 1, "worker only": 1,
                                  "both": 1, "neither": 1})

    def test_changed_paths_include_tracked_and_untracked_worker_paths(self):
        with patch("rebuild_cost.git_paths", side_effect=[
                {"base.hpp"}, {"worker.cpp", "staged.hpp"}, {"new.cpp"}]) as paths:
            self.assertEqual(
                changed_paths("new-tip", "old-tip"),
                ({"base.hpp"}, {"worker.cpp", "staged.hpp", "new.cpp"}))
        self.assertEqual(paths.call_count, 3)

    def test_checkout_context_handles_empty_or_missing_reflog(self):
        with patch("rebuild_cost.subprocess.run") as run:
            run.return_value.returncode = 0
            run.return_value.stdout = ""
            self.assertEqual(checkout_context(), (None, None, None))
            run.return_value.returncode = 128
            self.assertEqual(checkout_context(), (None, None, None))

    def test_checkout_context_uses_reflog_entry_before_checkout(self):
        with patch("rebuild_cost.subprocess.run") as run:
            run.return_value.returncode = 0
            run.return_value.stdout = (
                "HEAD@{1700000000}\0new-tip\0checkout: moving to new-tip\n"
                "HEAD@{1699999999}\0old-tip\0commit: previous slot work\n")
            self.assertEqual(checkout_context(), (1700000000, "new-tip", "old-tip"))


if __name__ == "__main__":
    unittest.main()
