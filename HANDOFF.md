# Project handoff

## Scope

Reconstruct simulation-relevant functions from the pinned Linux Gathering Storm
XP2 build as a standalone library. Target C++17 as supported by Clang 6
and libc++ 6. The existing simulator still depends on some C++20 features.
Use the [native declaration tools](tools/reconstruction/README.md) for migration.
Work one native function at a time and
preserve call boundaries, ownership, types, numeric widths, rounding, ordered
state changes and gameplay RNG; add direct checks and record limits as functions
land. Use DWARF for ownership, signatures and inheritance. Keep major-civilization
choices and orders external. Exclude UI, graphics and presentation. Do not add
older-build support, save migrations or backwards compatibility. Production is
C++ only; Cargo launches the C++ checks.

Continue autonomous barbarian and city-state turns, including their shared
decision logic. Preserve scheduler behavior, action legality, state changes and
gameplay RNG consumption. See the [NPC worklist](docs/npc.md#autonomous-barbarians-and-city-states).

## Source and current records

Migrate existing implementations to `native/src` and focused checks to
`native/tests`. Include the owner's generated header. Keep one original
`// Linux XP2 RVA 0x...` comment per address above its implementation.
After building the native archive, run `python3 -B tools/reconstruction/progress.py`
to generate `target/reconstruction/progress/remaining.tsv`. This is the queue
for header migration. It separates source coverage from emitted symbols.
Compare migrated functions against the pinned image as described below.

## Current goal

Match the disassembly of every in-scope function in the native tree using
Clang 6 at `-O1`. Use fresh agents with `fork_turns: "none"` in
persistent worktrees. Give each agent a group of related files, balancing
groups by the sizes of the XP2 methods. Draft the missing bodies together,
then repeat `--file path.cpp RVA ...` for each file in one matcher invocation.
Iterate on the group until each method matches or has a specific blocker.
Report results by address.

1. Keep ten `gpt-6-luna` agents at xhigh effort on files with missing
   implementations. Finish the missing bodies in each file first. Check
   whether a missing symbol belongs to a template, lambda or implicit member
   that should be emitted by an existing caller.
2. Keep ten Luna agents at xhigh effort on functions with only one recorded
   attempt. Check uncertain histories before classifying them as repeated
   failures. A rebuild alone does not establish another attempt.
3. Once only repeated failures remain, reduce concurrency to three
   `gpt-6.3-astra` agents at high effort to review them.

Keep the C++ readable and
faithful to DWARF. Preserve original calls, types and observable behavior.
Do not use inline assembly, fake state or compiler tricks to force a match.

Use the [matching workflow](tools/reconstruction/matching.md) for incremental
code generation. Only exact bytes and fully verified relocations count.
Root coordinates shared declarations, template and EASTL fixes, then
rechecks affected files and returns newly unblocked work to the queue.
Keep optimized matching separate from Debug behavior tests.

The simulator's `include`, `src` and `tests` trees share the same module paths. Follow
native ownership under `GameCore`, `GameEffects`, `Hex` and related directories.
Use PascalCase for class and topic files, including simulator integrations.
Use generated XP2 declarations and native namespaces for migrated code.
Keep the hotseat driver outside the native library. Use PascalCase for nested
namespaces.

Use the generated [runtime worklist](docs/runtime_worklist.md) for pending
simulator decompilations. Keep historical sampling totals separate. [Function records](docs/functions/)
connect native addresses to implementations, direct checks and known limits.
The guides under `docs/templates` describe shared generic C++ families and
their evidence.

Keep declarations in headers and ordinary function bodies in matching source
files. Forward-declare borrowed types where sufficient and include definitions
for complete types. Keep templates, constexpr bodies and in-class defaults in
headers when required.

For fields and signatures, use the native C++ types identified by original
DWARF. Add accurate forward declarations or include definitions for native
dependencies. Do not use `xp2::Type`, `xp2::Name`, `xp2::Specialization` or
`xp2::NativeCall` to stand in for native types or select overloads. Keep a tag
helper only when original DWARF identifies it as an actual native type.

Rows marked `scaffold=partial` point to existing definitions and, when
available, their recorded checks. Review the retained assembly and limits
in the function records, such as [tree execution](docs/functions/tree_execution.tsv),
before extending a partial.

The sequential hotseat driver in `src/Simulation/Hotseat.cpp` runs a partial
synthetic scenario. It accepts external choices for research,
civics, government and policies, building production, worker locks, yield
preferences, gold purchases and end-turn messages. See [README.md](README.md)
and [hotseat details](docs/hotseat.md). The 15-turn check in
`tests/GameCore/Game/Instance.cpp` compares computed city and player state
and gameplay RNG on synthetic terrain with supplied rules. Archived XP2
captures separately check scheduler handoffs and selected state.

## Reconstruct a native function

1. Select a candidate from the [current worklist](docs/runtime_worklist.md).
   Check its caller, actor, mode, rules and equivalent existing behavior before
   adding a separate method. Use source and test homes when present. For
   `scaffold=missing`, read its function record and search for an existing
   partial definition and retained listing.
2. Inspect the GNU objdump listing in the pending body or run
   `python3 -B tools/xp2.py 0x...`. Use the pinned Linux image and DWARF. Do not
   use Capstone or a decompiler.
3. Preserve call boundaries where callees remain pending. Test the function
   directly, including rejected operations where applicable. Record evidence,
   omitted branches and uncertainty in `docs/functions/`.
4. Put the original address immediately above every reconstructed definition,
   including inline definitions and overloads, as
   `// Linux XP2 RVA 0x...`. Keep local helpers untagged. Code reconstructed
   from the Civ6 executable uses `// Linux Civ6 VA 0x...` instead; see
   [host code](docs/stitching.md#host-code). When a method is complete, remove
   its pending assembly and source/test markers. Keep its `// XP2 declaration
   0x...` marker in the original scaffold header as declaration provenance.
   That marker never identifies an implementation. Describe partial behavior
   and missing branches in its record.
5. Follow the focused build and audit steps in the
   [implementation guide](docs/stitching.md). Refresh generated audits after
   changing source markers or function records.

## Evidence and local research

Keep live original-engine comparisons, archived XP2 captures and computed C++
checks distinct. A live comparison calls the pinned engine on matching inputs.
An archived comparison checks recorded output or state for a specific scenario.
Ordinary C++ checks exercise computed behavior, often with synthetic inputs;
passing them alone does not establish parity. Captures establish only the
observed cases, not every branch or a complete match. State which fields, RNG
draws and state changes were compared.

Target identity: Steam build 15296837, Aspyr 1.0.12.9, changelist 363760.
The supplied research checkout is `/home/phulin/c6-re` at
`cd6565e7e76cabbff0ec59181887d14b00794e95`. The pinned library is
`../c6-assets-linux/libGameCore_XP2.so`, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The host executable it imports from is `../c6-assets-linux/Civ6`, SHA-256
`106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`.
The annotated Ghidra project is `../c6-ghidra/projects/c6-linux.gpr`;
its identity record is `../c6-ghidra/DB-IDENTITIES.json`. Use isolated
temporary copies for concurrent investigations and leave the shared project
untouched.

For inventory evidence, see
`../c6-native-arena/artifacts/accepted-inline-stack-perf-100r/perf-script.txt`
and `../c6-re/docs/native-arena-current-stack-perf.md`. Turn evidence includes
`../c6-re/evidence/linux/small-player-turn-31769.json` and
`../c6-re/artifacts/linux-plantation-luxury/native-1/action/round-1-owner1/turn-readiness.jsonl`.
Growth notes are in `../c6-re/docs/linux-granary-growth.md`. Some required
local catalogs are ignored by Git. Keep binaries and captures out of source
control.

## Build and verification

CMake builds the C++ library, CLI and standalone check executables. EASTL and
EABase are pinned in `cmake/EASTL.cmake`. `cmake/SQLite.cmake` pins SQLite
3.18.0, the version statically linked into Civ6. Query planners differ between
releases, so do not substitute the system library. `Cargo.toml` and `tests/checks.rs` only launch C++ checks.

Keep one persistent Ninja build in `target/cpp` per checkout. Configure it
in place on first use or when settings need to change. Reuse it without
cleaning. All test builds must be incremental and unoptimized. Do not use
Release or other optimized builds for testing. Production build options
remain unchanged.

~~~sh
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Debug -DC6_CHECKS=ON \
  -DCMAKE_CXX_FLAGS_DEBUG="-O0 -g0" -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=OFF
~~~

Before handing off, each worker must build the affected targets incrementally
in their own worktree and run the focused tests there. Report the targets and
results. During integration, reuse passing results unless integration changes
warrant a rerun. Optional `-O0 -fsyntax-only` checks with local headers
supplement the required build and tests.

~~~sh
cmake --build target/cpp -j 8 --target check_formation_commands
cargo nextest run --locked -E 'test(=formation_commands)'
~~~

For the full incremental build and default checks, run

~~~sh
cmake --build target/cpp -j 8
cargo nextest run --locked
python3 -B tools/stitch_audit.py
python3 -B tools/inline_assembly.py
python3 -B tools/host_audit.py
~~~

Keep tools that require optimized code generation separate from routine
tests. The `allocator_assembly` probe uses `-O3 -DNDEBUG` and
`factory_assembly` uses `-O2`. Exclude both from the ignored checks.

The ignored checks require the matching executable, assets, sysroot and
fixture catalogs, a clean committed checkout, and any local research material
used by its fixtures. Run one original-engine runner at a time.

~~~sh
cargo nextest run --locked --run-ignored all --success-output immediate \
  -E 'not (test(=allocator_assembly) or test(=factory_assembly))'
~~~

## Scoped work and integration

Root coordinates integration and publication. For work outside the matching
waves above, use fresh
`gpt-6-luna` agents at xhigh effort for mechanical tasks; use fresh
`gpt-6.3-astra` agents at medium effort for other scoped work. Start with
`fork_turns: "none"`.

The ten reusable worktrees are
`/home/phulin/.codex/worktrees/c6-slot-{1..10}/c6-decomp`, on scoped
`codex/` branches. Check status before reuse, preserve concurrent edits and
retain each slot's build directory. Use explicit paths for staging and
`git commit --only -m "..." -- <paths>`. After slot checks are green, rebase
the completed branch onto current local `main`, fast-forward `main`, and push
`main` after each successful fast-forward. Rely on green slot results instead
of duplicating the same tests during integration.
