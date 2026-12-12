# c6-decomp handoff

Continue in `/home/phulin/c6-decomp` on local `main`. There is no published remote for this work.

## User intent

Build a fresh, standalone C++20 simulator by reconstructing the simulation-relevant Linux Gathering Storm GameCore functions one at a time from the user-supplied material. Ignore the Rust simulator entirely. Exclude UI, graphics, and presentation. Preserve the logical data structures, ownership, numeric widths, rounding, and ordered state changes. Native addresses, padding, vtables and identical in-memory layouts are unnecessary. Add direct unit tests for each function as it lands. Compare results and changes to state against the original, including RNG consumption and rejected operations. Report the limits of the evidence.

## Where to resume

1. Use the function inventory to choose coherent groups of related gameplay functions. Start with the existing Linux research under `/home/phulin/c6-re`. Supplement gaps with the matching executable and annotated project.
2. Connect the sequential hotseat scheduler to gameplay one dependency at a time. The current six-round fixture checks the observed handoffs with external decisions. Integrate player and world work, queued messages and the effects on gameplay state and RNG. Preserve a clear boundary between injected inputs and simulated state.
3. Connect production completion to the city's actual yields and population callbacks. The two-step Granary test in `tests/game.cpp` still supplies the building and citizen yield changes. Keep unsupported commands explicit and preserve rejected cases as regressions.

## What works

The production build is C++ only. CMake builds a static library and a line-oriented CLI. `Cargo.toml` and `tests/checks.rs` are dependency-free launchers for the required test runner. They have no simulator dependency.

| Files under include/c6, src and tests | Scope and evidence |
|---|---|
| random | Random and ScopedRandom, counters, lock behavior, seed-only equality, copy vs assignment, normal 18-byte serialization. Live native comparisons cover Random operations and the normal wire format. ScopedRandom has direct tests. Legacy vectors are rejected. |
| geometry | PlotCoord, Hexspace, distance and adjacency overloads. Live checks on 44×26 and 84×54 horizontal cylinders. Native edge cases exposed 103 incorrect results in the first version. Commit 094b184 corrected the subtraction order and added regression tests. |
| combat | DamageParameters and CalculateDamage with average or synchronized draws. Tested against captured native results including RNG state. Assumes global extra damage 12 and the Linux x86-64 glibc math profile. Strength calculation, combat legality and applying damage are missing. |
| [growth](docs/growth.md) | City owns population and food in signed Q8 units. DoCityGrowth applies resolved food, housing, amenities, loyalty and modifiers. AddGrowth takes a modified delta. Population 1–1000 is an implementation limit. Full population callbacks are missing. |
| [turn](docs/turn.md) | Processor handles sequential hotseat activation and round boundaries. TurnEffects supplies world, policy, notification and diplomacy work. |
| [movement](docs/movement.md) | Directed movement costs, formation and unit movement accounting. Requires resolved plot, movement and zone of control inputs. Pathfinding and Move To execution remain open. |
| [research](docs/research.md) | Technology eligibility, costs, queues, progress, overflow and Eureka grants with explicit gameplay RNG. Supply the initialized graph and final yield. |
| [production](docs/production.md) | CityBuildQueue handles progress, estimates, modifiers, overflow and salvage for validated orders. Entity creation and other completion callbacks remain open. |
| calendar | Standard calendar and speed, Ancient start. Live checks include all schedule transitions, inverse queries and extrapolation. |
| [treasury](docs/treasury.md) | Tax collection, deal payments, maintenance, siphon losses and bankruptcy. Disbanding units requires a callback. |
| game | External commands, three independently seeded Random objects, sorted city IDs, versioned snapshots, replay and rejection checks. This is a partial driver. Setup and snapshots are local conventions. It cannot run a match. |

A smoke example after building is available through the CLI.

```sh
printf '%s\n' 'setup 11 22 33' 'city 9 1 3839' 'growth 9 768' 'snapshot' | target/cpp/c6-decomp game
```

The setup seeds are gameplay, map and policy. Growth should print `2 767`. See [README.md](README.md) for command formats and `tests/game.cpp` for examples.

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

At `b5302ef`, the live suite matched **175,895 rows**. These include 133,393 random and geometry cases, 1,006 turn to month and year queries, 25,044 inverse calendar dates, 15,000 population and surplus combinations, and 1,452 production estimates. The new rules fixture reads an initialized Standard game before PostInitialize. It checks arithmetic and definition lookups only.

Archived comparisons separately matched 32,444 damage cases, 54 scheduling boundaries over six rounds, 7,461 movement queries with nine intermediate states each and seven fields of one unit restoration. Keep live, recorded and unit-only evidence separate. Slot agents run their own tests before returning work. Integration can rely on those results without rerunning the same tests.

## Local evidence and working rules

- The user supplied the research workspace in `/home/phulin/c6-re` at `cd6565e7e76cabbff0ec59181887d14b00794e95`. The annotated Linux Ghidra database is in `../c6-ghidra/projects/c6-linux.gpr`. See `../c6-ghidra/DB-IDENTITIES.json`. Use isolated temporary copies for concurrent investigations. Leave shared projects untouched.
- Linux XP2 is Steam build 15296837, Aspyr 1.0.12.9, changelist 363760. `../c6-assets-linux/libGameCore_XP2.so` SHA-256 is `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The test runner verifies the matching host, nine asset hashes and 29 dependencies. Do not use the historical Windows build.
- For the inventory see `../c6-native-arena/artifacts/accepted-inline-stack-perf-100r/perf-script.txt` and `../c6-re/docs/native-arena-current-stack-perf.md`. For turn fixtures see `../c6-re/evidence/linux/small-player-turn-31769.json` and `../c6-re/artifacts/linux-plantation-luxury/native-1/action/round-1-owner1/turn-readiness.jsonl`. For growth see `../c6-re/docs/linux-granary-growth.md`. Some required local catalogs are ignored by Git.
- Each agent may investigate the supplied material, implement the observed behavior and write direct tests in the same assignment. Record evidence, references and uncertainty. Keep game code, binaries, captures and decompiler output out of source control. Production must remain independent. The user explicitly wants a fresh effort with no Rust simulator reference.
- Root coordinates integration and publication. Use fresh `gpt-6.3-astra` agents at high effort with `fork_turns: "none"` for scoped tasks. The five reusable slots are `/home/phulin/.codex/worktrees/c6-slot-{1..5}/c6-decomp` on branches `codex/slot-{1..5}`. Check status before reusing a slot, preserve concurrent edits and retain its build directory. Rebase completed branches onto local `main` and fast-forward to keep history linear. Use only explicit paths for Git staging and `git commit --only -m "..." -- paths...`. Use 300-second or longer waits and output limits of 10,000 tokens.
