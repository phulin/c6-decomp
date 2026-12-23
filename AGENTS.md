# Tool usage

Set every poll and wait timeout to at least five minutes (300 seconds). Let the call return early when the operation completes or a relevant update arrives.

Set `max_output_tokens` or `max_tokens`, whichever the tool supports for limiting returned output, to 10,000.

Batch independent file reads and searches into a single tool call when practical.

# C++ compatibility

Use only C++17 language and library features supported by Clang 6 and
libc++ 6 for new C++, including generated headers and tests. Avoid adding
dependencies on C++20 facilities still present in the simulator.

# Test builds

Use incremental builds only for testing. Keep one persistent Ninja build in
`target/cpp` per checkout, including each worktree. Reuse the build directory
without cleaning it. Configure in place only on first use or when settings
need to change.

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
~~~

Before handing off, each worker must build the affected targets incrementally
in their own worktree and run the focused tests there. Report the targets and
results. During integration, reuse passing results unless integration changes
warrant a rerun. Optional `-O0 -fsyntax-only` checks with local headers
supplement the required build and tests. Do not use Release,
optimized builds or one-off compilations for tests. Keep code generation
tools that require optimization separate from routine verification. These
testing rules leave production build options unchanged.

For native work, use the [Clang 6 setup](tools/reconstruction/README.md)
and run `python3 -B tools/reconstruction/check.py --test native/tests/Example.cpp`
with your focused test path. This uses the same persistent build directory
with a separate Ninja log. Report its costs with
`python3 -B tools/rebuild_cost.py --native`.

Before a build, coordinate shared header edits and let them settle so all
workers compile against a stable interface. When adding an independent
library source, check whether it will shift later 60-file unity batches.
List new standalone modules in `cmake/StandaloneSources.cmake` before the
first build to keep existing batches stable. Moving an existing source out
of a batch can itself cause a large rebuild.

If a tracked source or header changes during a build, inspect
`tools/rebuild_cost.py` for potential stale
objects after the build. Rebuild affected targets and rerun focused checks
before relying on results when it reports a match.

## Scaffold declaration provenance

Keep each `// XP2 declaration 0x...` marker in its original scaffold header
when completing a method. Pending scaffolds still require one declaration
marker, one source pending marker and one test marker. Implemented and partial
records may retain the declaration marker. It does not establish or count as
an implementation. Do not remove it while moving a method from a pending
source body to an implementation, since changing the shared header can rebuild
unrelated targets.

# Native disassembly matching

Review related files together and compare the group after each round of
edits. For each mismatch, try at least three distinct source changes before
reporting a blocker, unless the method matches sooner. A baseline run,
an unchanged rebuild or a cosmetic edit does not count. Keep trying while
the evidence suggests a useful next experiment. Preserve defined behavior.

Use XP2 source lines, columns and local scopes to check the order of guards
and declarations. For extra branches near exception cleanup, compare which
calls share a cleanup target and check visibility of getters, iterators and
template definitions. When a method remains blocked, report the RVA, the
changes tried, their effect on the comparison and any shared definition
needed from the coordinator. Retain verified improvements and remove failed
experiments.

# Assigning the next batch

Before starting a new agent, check which workers just finished and how much
of their context the next batch can use. Prefer a prompt follow-up in the same
slot when the work shares files, call paths or a compiler issue the worker
just investigated. A recent prompt may still be cached. Use a fresh agent
when the overlap is small or stale context would be misleading. Preserve the
incremental build in either case and tell returning workers which branch and
files have changed.

# Worker handoff

Each worker must briefly state what they knew at the start, what they wish
they had known, and one practical change that would have saved time. Be
specific. Write "none" for any point that does not apply.

Build workers run `python3 -B tools/rebuild_cost.py` before handoff and
report the checkout SHA, distinct objects, inherited and local rebuilds,
repeats, stale matches and any bottleneck. The coordinator should address
recurring causes. The default window starts at the last Git checkout in
this worktree. Use `--since <Unix-seconds>` for a different start.
Ninja records successful steps by output mtime. Failed steps and log
compaction can leave work uncounted. Summed elapsed compile time includes
overlapping jobs and measures neither CPU time nor build duration.
By default, touched headers that differ from the checkout commit (including
uncommitted and new files) rank separately from those with matching content.
Rebases can introduce differences too. With `--since` or no comparison,
all touched headers rank together. Dependency counts are leads only.
The report runs Ninja on a private dependency snapshot. Mid-build results
can be incomplete. Avoid running `ninja -t deps` directly on a live build
because log compaction can discard later records.

Reports from `tools/rebuild_cost.py` also count distinct successful object files by whether current Ninja dependencies include paths changed between the previous slot tip and checkout, paths changed by the worker, both, or neither. This dependency graph is indicative. If an explicit `--since` predates the latest checkout, path-origin counts are skipped.
