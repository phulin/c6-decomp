# Project handoff

## Scope

Recover simulation code from the pinned Linux Gathering Storm XP2 build as
readable C++17 that compiles to the original instructions. The scope includes
autonomous barbarian and city-state decisions and shared gameplay logic.
Keep major-civilization orders external. UI, rendering, presentation and
generic library code are outside the reconstruction.

## Working on the library

Use the [build guide](tools/reconstruction/README.md) and
[matching workflow](tools/reconstruction/matching.md). The full comparison
catalog covers the entire image. Its score counts in-scope addresses, including
template instantiations and local functions. [data/ports.tsv](data/ports.tsv)
lists the subset of symbols checked when building the archive.

- Work in `src/` and `tests/` under the corresponding C++ namespace. Host
  substitutes used by tests belong in `tests/support/`.
- Use DWARF for class ownership, inheritance, fields and signatures. Fix
  generated declarations in the generator or its inputs. Generated headers
  live under `target/reconstruction/generated/include/`.
- Read the original instructions with `python3 -B tools/xp2.py 0x...`. Preserve
  call boundaries, side effects, numeric widths, rounding and RNG consumption.
  Avoid decompiler output, inline assembly and placeholder types.
- Keep each `// Linux XP2 RVA 0x...` immediately above its definition. Local
  helpers need no address. [Shared template families](docs/templates/) can
  represent many original addresses with one definition.
- Run focused Debug tests and compare the affected files separately with
  Clang 6 at `-O1 -fno-strict-aliasing -g`. Count identical instructions
  and verified relocations. Check host integration separately.

## Evidence and local research

Keep live original-engine comparisons, archived XP2 captures and computed C++
checks distinct. A live comparison calls the pinned engine on matching inputs.
An archived comparison checks recorded output or state for a specific scenario.
Ordinary C++ checks exercise computed behavior, often with synthetic inputs.
Passing them alone does not establish parity. Captures establish only the
observed cases, not every branch or a complete match. State which fields, RNG
draws and state changes were compared.

The target is Steam build 15296837, Aspyr 1.0.12.9, changelist 363760.
The supplied research checkout is `/home/phulin/c6-re` at
`cd6565e7e76cabbff0ec59181887d14b00794e95`. The pinned library is
`../c6-assets-linux/libGameCore_XP2.so`, SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.
The host executable it imports from is `../c6-assets-linux/Civ6`, SHA-256
`106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`.
The annotated Ghidra project is `../c6-ghidra/projects/c6-linux.gpr`.
Its identity record is `../c6-ghidra/DB-IDENTITIES.json`. Use isolated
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
