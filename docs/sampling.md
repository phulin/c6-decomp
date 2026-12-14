# XP2 graph omissions and random source audit

The [stock graph](graph.md) can report zero selected pending tasks while
still reaching thousands of pending native functions. A random audit
suggested three different interventions. Check roles **after** reachability,
add entry points for other gameplay contexts, and recover missed dispatch
edges. The resulting [expansion](../target/graph/sampling_expansion.tsv)
records 1,445 distinct pending addresses with a representative path for
each. Of those, 232 already belonged to the baseline callback queue.
Use the [combined queue](runtime_worklist.tsv) for deduplicated work.

## Census of all pending addresses at a27670a9

The [census](../target/graph/sampling_census.tsv) groups all 61,281
pending source markers by first barrier and role. Exclusions take precedence.
The final column counts candidates identified by the expanded searches.

| First barrier | Pending | Selected |
|---|---:|---:|
| Stock reached the function but its role fell outside the task estimate | 5,150 | 111 |
| Boundary excluded it, including AI, modes and output | 15,963 | 676 |
| Adding recorded functions as roots reached it | 532 | 4 |
| Neither stock nor the record-root walk reached it | 39,636 | 654 |
| **Total** | **61,281** | **1,445** |

**Role filtering.** Of the 5,150 stock-reached entries, 3,405 were labeled
shared, 913 plumbing and 25 script. The audit retained 93 gameplay leads
with `stock-path` confidence. These cover 36 rule argument lookups,
21 queue mutations, 15 symmetric deal queries, 14 script operations and
7 hex conversions or checks. For example, a production request can reach
queue movement at `0x285fff0` through `0x285a7c0`, while the unit operation
continuation root `0x2da1d70` reaches `TryScriptCallback` at `0x2d9d360`
through `0x2d9d530`. Check ordering, rejected operations and equivalent
caller logic. Eight additional stock-reached rule loaders are conditional
on replacing supplied definitions. The role screen still omits generic
signal storage, allocators, iterators and formatting.

**Missing roots and dispatch.** Each experiment starts a separate
breadth-first walk. Follow direct calls and jumps, selected virtual targets,
recorded dispatch pairs and callback registrations. Exclude stack-only
descendant edges from these experiments. Keep the original boundaries
except for the specific NPC and mode experiments. The table counts seed
addresses before exclusions. The last column assigns each result once,
in table order after the stock role pass. The full [scenario table](../target/graph/sampling_scenarios.tsv)
also counts reachable addresses before screening. There is overlap between
walks, including paths already covered in the other worklists.

| Added roots | Seeds | Additional candidates |
|---|---:|---:|
| Registered primary slots outside stock, with inactive unit handlers and text slots filtered | 259 | 0 |
| Primary slots of classes referenced by baseline DLC XML tasks | 215 | 176 |
| Barbarian and city-state roots only, with their policy dependencies enabled | 59 | 613 |
| Optional gameplay managers or handlers behind a stock boundary and baseline mode tasks | 251 | 91 |
| Definition builders for types read in stock, excluding names, agendas and presentation families | 210 | 202 |
| Registered Lua mutation names matched in non-UI scripts | 102 | 95 |
| Unconfigured classes sharing an observed family and byte slot | 133 | 44 |
| Initialization and removal slots on those sibling classes | 328 | 123 |

The `conditional` group has 1,090 entries including NPCs, DLC, optional
modes and native catalog loading. Shared NPC paths may contain branches
that only a major player takes. Verify the actor before implementing them.
The 262 `review` entries come from Lua or sibling searches. Lua name matches
can select unrelated receivers. Rule siblings can be inactive or obsolete.
The searches retain script function pointers and same-owner event references
from initialization. Five selected callbacks used these extra event edges,
including the team capture example below. A slot, reference or static path
alone does not demonstrate execution.

**Indirect-call check.** In the [dispatch counts](../target/graph/sampling_dispatch.tsv),
5,917 stock indirect sites had no static candidate, while 2,769 had at
least one. These include host calls and possible switches. Virtual selection
counts describe candidate rows and cannot be summed as unique targets.
The [runtime captures](runtime_effects.md) show 109 distinct site/target
pairs. Static prediction missed 31 across 17 sites, including 11 effects
at `0x2334a2b`. All 31 targets already had implementation records. The
misses reveal how a call can escape static analysis even when its target is
known elsewhere. The script merges the exact pairs and separately tests
other primary tables in the observed family. That extrapolation recovers
the sampled level mutation and identity calculation without selecting
every method in every class.

## How the sample guided the search

At `a27670a9`, a random audit of pending C++ sources and functions found
**31 review leads beyond the 330-row callback queue**. Fifteen were distinct
Barbarian or city-state roots, and sixteen were conditional follow-ups.
Another 18 sampled functions were already queued. These counts describe
[285 distinct sampled RVAs](sampling.tsv). They do not estimate the number
of missing mechanics. Some draws deliberately oversample likely misses,
and a pending native address can have equivalent logic in an existing caller.

* **Rule selection.** The file draw found `TeamCapturedCities`. Its initializer
  `0x2342a40` takes a reference to `0x2342b00` at `0x2342a51`. The callback
  reads the city owner's team and calls `SimpleCollection::AddItem` at
  `0x2342b50`. No configured root selected this class. Verify which rules
  attach it before connecting the listener. In another sampled file,
  Gran Colombia's unit-cost yield grant `0x236c3d0` already had DLC XML
  evidence in the baseline queue despite missing the stock walk.
* **Disconnected callees.** Both `AdjustUnitMaxLevel::Apply` and `Remove`
  (`0x23596a0`, `0x23596c0`) call `ChangeMaxUnitLevel` at `0x2422c30`.
  Neither effect method was selected. Similarly the calculated identity
  percentage `0x28777d0` has direct callers `0x23a9a60` and `0x23a9b80` in an
  unconfigured strength effect. Testing only registrations or only setters
  would miss part of either contract.
* **AI boundary.** The external-choice stock graph drops AI policy.
  [NPC roots](npc.md) recover separate evidence for Barbarian raids and
  city-state upgrades. A city-state path through `0x2138af0` also reaches
  unit naming at `0x2a01040`. Check delegated RNG consumption before
  omitting it. A graph path alone cannot show that a city-state ever takes
  that branch. Avoid importing major-player strategy.
* **No direct caller.** The sample retained conditional checks such as
  emergency city ordering at `0x29319a0`. Its outgoing calls read a roster
  and plot indices, but a live trigger remains unverified. Inspect indirect
  or script entry points and check for equivalent existing behavior first.

The same review found legitimate omissions. At `0x2da2305`, XP2 dispatches
Build Improvement eligibility to implemented `0x2dc2230` instead of
`0x2d972f0`. At `0x2da23d3`, Build Route starts at implemented `0x2dc58f0`
instead of `0x2d98fc0`. The only direct callers of corps resource cost
`0x285d510` fill and check a cache. The Barbarian helper `0x2832e20`
was filtered because its vector type mentions AI, yet camp creation
`0x282fcb0` calls it directly. Check append order inside that existing
implementation. No separate container port was selected.

## Sampling and reproduction

Run `python3 -B tools/sampling.py` at the repository root with the
[graph](graph.md), [unvisited](unvisited.md) and [NPC](npc.md), Lua and [runtime dispatch](runtime_effects.md) tables
in `target/graph` generated for the baseline. The script reads markers and
the original queue from Git at `a27670a9`. Run this before regenerating the combined worklist. The sampling TSV paths refer to that
revision. Use the RVA to find current locations after moves.

Each draw takes the lowest SHA-256 digests of the UTF-8 string
`a27670a9/<draw>/<key>` without replacement. Keys are repository paths for
files and lowercase hexadecimal RVAs including `0x` for functions.
The file draw selected 32 of 1,833 source files with pending markers.
Across their 788 pending addresses, the table retains one random
representative per file (`within-file`) plus all behavior, access and
unconfigured-rule entries. It records 40 addresses from those files.

| Draw | Population | Drawn | Already queued | Additional leads |
|---|---:|---:|---:|---:|
| file | 1,833 files | 32 files | 3 | 2 |
| address | 61,281 | 64 | 1 | 0 |
| behavior-review | 214 | 40 | 3 | 4 |
| access-adapter | 429 | 32 | 0 | 3 |
| unconfigured-rule | 380 | 24 | 11 | 7 |
| lifecycle-service | 3,460 | 24 | 0 | 0 |
| mixed | 69 | 24 | 0 | 1 |
| npc | 1,066 | 24 | 0 | 0 |
| barbarian | 41 | 8 | 0 | 8 |
| city-state | 16 | 8 | 0 | 8 |

The first two draws use the full pending source population. The next four
use unvisited categories, followed by the graph's mixed role. The `npc`
draw searches symbol heads for Barbarian, CityState, MinorCiv or FreeCit.
The final two draw directly from pending NPC roots. Overlapping draws share
a row. One team callback initializer appears in two draws and one concurrent
node serves both NPCs.

`candidate=1` flags a baseline task, sampled NPC root or manually selected
lead. `skip=1` marks eight reviewed exclusions from separate work.
Rows with both flags zero received an initial screen only. They remain
eligible for independent review. The analysis used symbols, registration
and call evidence, including `direct.tsv`, `references.tsv` and `virtual.tsv`.
It did not execute the sampled functions or establish stock parity.
