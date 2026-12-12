# c6-decomp handoff

Continue in `/home/phulin/c6-decomp` on local `main`. The last tested code commit is `e8bb905a43dc558c73dabbe7997962f59f1fc945`. This is a new repository. There is no published remote for this work.

## User intent

Build a fresh, standalone C++20 simulator by reconstructing the simulation-relevant Linux Gathering Storm GameCore functions one at a time from the user-supplied material. Ignore the Rust simulator entirely. Exclude UI, graphics, and presentation. Preserve the logical data structures, ownership, numeric widths, rounding, and ordered state changes. Native addresses, padding, vtables and identical in-memory layouts are unnecessary. Add direct unit tests for each function as it lands. Compare results and changes to state against the original, including RNG consumption and rejected operations. Report the limits of the evidence.

The user also asked **how many functions are simulation-relevant**. That total remains unknown. The scope investigations were interrupted before finishing. A preliminary analysis of a 100-round headless profile found 2,782 sampled XP2 function entries under selected gameplay paths, before final filtering for presentation and support code. This is a workload sample and cannot establish the required count. The 53,043 directly named GameCore addresses and 178,452 Ghidra functions are also unsuitable as denominators. Neither accounts for what the simulation actually needs.

## Where to resume

1. Finish the scope inventory. Identify entry points for setup, decisions, command validation and execution, turn progression, NPC work, state queries and victory. Trace direct calls, virtual dispatch, registered callbacks and gameplay scripts. Cross-check against headless profiles. Deduplicate aliases by module and entry address. Separate confirmed simulation functions, shared helpers, excluded presentation code and unresolved edges. Report the scope and count for each set. Avoid equating a sampled stack or namespace filter with a complete census.
2. Establish the first end-to-end turn fixture. Start with one player ending their activation, another becoming ready in the same round, then a handoff that advances the round. Compare player, turn, phase, pending decisions, resulting gameplay state and RNG streams at each boundary. Stock `Processor::EndTurn` at RVA `0x2a0c750`, `Update` at `0x2a0cb70`, and `BeginTurn` at `0x2a0c460` are research starting points. Only `IsNewTurn` has been implemented. A counter increment alone would skip player and phase processing, world upkeep and activation.
3. Expand live comparisons to the existing growth and calendar functions. Verify city population side effects and economic modifiers separately. Add direct tests for new functions before composing them. Keep unsupported commands explicit and preserve failure cases as regressions.

## What works

The production build is C++ only. CMake builds a static library and a line-oriented CLI. `Cargo.toml` and `tests/checks.rs` are dependency-free launchers for the required test runner. They have no simulator dependency.

| Files under include/c6, src and tests | Scope and evidence |
|---|---|
| random | Random and ScopedRandom, counters, lock behavior, seed-only equality, copy vs assignment, normal 18-byte serialization. Live native comparisons cover Random operations and the normal wire format. ScopedRandom has direct tests. Legacy vectors are rejected. |
| geometry | PlotCoord, Hexspace, distance and adjacency overloads. Live checks on 44×26 and 84×54 horizontal cylinders. Native edge cases exposed 103 incorrect results in the first version. Commit 094b184 corrected the subtraction order and added regression tests. |
| combat | DamageParameters and CalculateDamage with average or synchronized draws. Tested against captured native results including RNG state. Assumes global extra damage 12 and the Linux x86-64 glibc math profile. Strength calculation, combat legality and applying damage are missing. |
| growth | City owns population and embeds CityGrowth food in signed Q8 units. Economic supplies speed scaling, food consumption, housing and thresholds. Tests include starvation and Granary carryover. Population 1–1000 is an implementation limit. Growth takes an already modified delta. Full population callbacks are missing. |
| calendar | Standard calendar, Standard speed, Ancient start and IsNewTurn. Tests use instruction-derived behavior and rules data. No live numeric calendar comparison yet. |
| game | External commands, three independently seeded Random objects, sorted city IDs, versioned snapshots, replay and rejection checks. This is a partial driver. Setup and snapshots are local conventions. It cannot run a match. |

A smoke example after building is available through the CLI.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'growth 9 768' 'snapshot' | target/cpp/c6-decomp game
```

The setup seeds are gameplay, map and policy. Growth should print `2 767`. See `tests/game.cpp` for command examples. The CLI help mentions a README which has yet to be written.

## Reproduce verification

```sh
cd /home/phulin/c6-decomp
git status --short --branch
cmake -S . -B target/cpp -G Ninja -DCMAKE_BUILD_TYPE=Release -DC6_CHECKS=ON
cmake --build target/cpp -j 8
cargo nextest run --locked
# After committing the exact tested paths and confirming a clean checkout
cargo nextest run --locked --run-ignored all --success-output immediate
```

Rebuild C++ after edits. Cargo only runs the existing binaries. Native comparisons require a clean committed checkout and the local assets, sysroot and fixture catalogs. Only one original-engine runner may be active. Keep the generated files under `target/`.

The interrupted terminal command finished successfully. **All eight suites passed** at `e8bb905`, six C++ test executables plus two comparison suites. `target/cpp/runs/native-u4vvji0p/report.json` records versions, file hashes, commands and results for the live run. `tests/native.py` compared 3,072 random cases, 65,536 additional bounds with varied seeds, 7,985 geometry cases, 17,040 additional distance cases and 39,760 neighbor cases. That is **133,393 live comparisons**. `tests/damage.py` separately matched **32,444 archived cases** comprising 32,364 average and 80 randomized damage cases. These results establish agreement on tested observations only. Keep live, recorded and unit-only evidence separate.

## Local evidence and working rules

- The user supplied the research workspace in `/home/phulin/c6-re` at `cd6565e7e76cabbff0ec59181887d14b00794e95`. The annotated Linux Ghidra database is in `../c6-ghidra/projects/c6-linux.gpr`. See `../c6-ghidra/DB-IDENTITIES.json`. Use isolated temporary copies for concurrent investigations. Leave shared projects untouched.
- Linux XP2 is Steam build 15296837, Aspyr 1.0.12.9, changelist 363760. `../c6-assets-linux/libGameCore_XP2.so` SHA-256 is `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The test runner verifies the matching host, nine asset hashes and 29 dependencies. Do not use the historical Windows build.
- For the inventory see `../c6-native-arena/artifacts/accepted-inline-stack-perf-100r/perf-script.txt` and `../c6-re/docs/native-arena-current-stack-perf.md`. For turn fixtures see `../c6-re/evidence/linux/small-player-turn-31769.json` and `../c6-re/artifacts/linux-plantation-luxury/native-1/action/round-1-owner1/turn-readiness.jsonl`. For growth see `../c6-re/docs/linux-granary-growth.md`. Some required local catalogs are ignored by Git.
- Read the user-provided workflow in `/home/phulin/c6-sim/AGENTS.md`. Keep research and implementation separate. Scoped investigators inspect the supplied material and report behavior, references and uncertainty. Implementation agents use those reports only. Keep game code, binaries, captures and decompiler output out of source control. Production must remain independent. The user explicitly wants a fresh effort with no Rust simulator reference.
- Root coordinates integration and publication. Use fresh `gpt-6.2-sol` agents at medium effort with `fork_turns: "none"` for scoped tasks per those instructions. Prior agents worked in reusable slots under `/home/phulin/c6-sim-slots/<slot>/target/c6-decomp`. Some working copies there are stale. Treat this repository as authoritative and preserve concurrent edits. Use only explicit paths for Git staging and `git commit --only -m "..." -- paths...`. Use 300-second or longer waits and output limits of 10,000 tokens. No active implementation process needs resuming.
