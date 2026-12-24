# Linux XP2 runtime callback audit

The [stock graph](graph.md) missed three collections. A fresh stack sample
showed `SimpleCollection::Items` calling `MajorTeams::GetItems` during
`CollectionRequirement::UpdateRequirements`. The default victory condition
selects this collection through `RequirementArguments.CollectionType`.
Looking up collection types only through `DynamicModifiers` skipped this
path. Seven argument rows name four collections, including three new ones.

The [ranked callback worklist](runtime_worklist.md) expands these findings into
individual addresses and the evidence behind their inclusion.

## Eight stock methods identified by the audit

The Information Era run reached all three initializers and all three
enumerators. The observed dispatch at `0x23271b2` used slot `0x60` in each
case. The last column lists two additional player roster change callbacks
identified statically. Neither fired in the observed window.

| Collection | Victory rules | OnInitialize (hits) | GetItems (hits) | Roster callback |
|---|---|---|---|---|
| MajorTeams | Default | `0x2340a40` (2) | `0x2340930` (2) | `0x2340be0` |
| TeamPlayers | Culture, religion, technology | `0x2342d90` (2) | `0x2342c70` (6) | `0x2342f30` |
| MajorOpposingPlayers | Culture, religion | `0x233fe40` (2) | `0x233fd50` (4) | — |

Exercise multi-player teams, elimination and player addition to check
membership and invalidation. Two other unrecorded entries fired at explicit
probes. All 21 sampled stacks containing `City::Resources::GetLocalResourceTypes`
(`0x28c6a40`) came through AI city knowledge. `Gossip::Manager::OnTurnStart`
(`0x29b1f60`) warrants a separate check for effects beyond reporting.
Neither is included in the eight.

## Where to look next

The instrumented ApplyEffect call at `0x2334a2b` dispatched 2,838 times
to 76 concrete effect classes but only 11 distinct target addresses. Many
share an Apply method that then dispatches to a typed city, player or unit
method at slot `0x68`. Inspecting the second call matters for identifying
the behavior. The two exact runs also recorded 13 building attachment
entries, 260 PlayerHasBuilding completion callbacks and 48 CityHasBuilding
change callbacks. A single completion can notify many listeners.

At `982b214f`, matching slots on related tables yielded 91 unrecorded target addresses.
Of these, 33 had matching modifier definitions and uses in the supplied
DLC XML. Twenty have uses outside mode and scenario filenames. These are
review leads. XML can describe alternate configurations, overwritten rules
or disabled content. This pass reads Row elements in top-level data XML
and does not apply mod load order, SQL or updates.

| Candidate trigger | Native method | Evidence in supplied DLC data |
|---|---|---|
| João III meets a civilization | `0x2354950` AdjustTradeRouteCapacityOnMeeting | Portugal leader trait |
| Vietnam plants woods or places a specialty district | `0x234c240`, `0x236ff50` | Vietnam civilization traits |
| Gaul places a specialty district next to the city | `0x2370120` | Gaul civilization trait |
| Biosphère counts rainforest, marsh and woods | `0x236f190` GrantYieldPerFeatureTypeInCity | Three building modifiers |
| Catherine completes a luxury project | `0x236d7a0`, `0x236eff0` | Tourism and culture from excess luxuries |
| Hanno grants a unit or a meteor grants a unit | `0x236da80` GrantUnitByClassAndApplyAbility | Babylon and Gran Colombia/Maya |
| Matthew Perry or Zhou Daguan activates | `0x235e7a0`, `0x236aa30` | Babylon Great People |

The broader [worklist](runtime_worklist.md) also resolves DLC references
to base-game modifier definitions and accepts both `ModifierID` and
`ModifierId`. Check XP2 overrides before connecting a callback. The
Byzantium and Gaul XP2 removal file deletes the three Biosphère science
modifiers. The isolated callback tests do not imply a live XP2 attachment.

Of 17 distinct validation event names from the fixture's
`Resolutions.ValidationLua`, 16 have registrations in the supplied
`worldcongress.lua`. The World Religion row in `expansion2_congress.xml`
uses `WC_Validate_RegliousBan`. No corresponding handler was found in
the supplied Lua files. Its runtime fallback remains unverified.

For the pinned database, the probes saw classes corresponding to 61 of
194 leader-associated rule types, 16 of 93 civilization types and 23 of
106 building types. These sets overlap. A class hit can come from any
source. The counts do not measure how many leaders or buildings work.
The class-local method screen found only AI diplomatic preference methods
missing under leaders and none under buildings. This screen omits inherited
logic, external bindings and code outside the selected method names.

To exercise additional implemented classes, try Gilgamesh with an alliance,
England with building production, and Golden Gate Bridge with tile improvements.
Their rule trees reference 28, 9 and 6 unobserved types respectively,
including inherited and shared rules. The ranking counts each type only once
per domain and makes no prediction that every condition will pass.

## Evidence and reproduction

An Ancient seed 17 run sampled 4,709 distinct XP2 addresses across 50 turns
including initialization and shutdown. Two separate seed 23 runs used the
arena recorder rendezvous and GDB instruction breakpoints. Ancient completed
50 turns. Information completed 10 with native NPCs and the native cache.
The latter also probed typed effect tail jumps, requirement tests,
SimpleCollection dispatch and the eight candidate entries. The two runs
used different probe sets, so compare presence, not rates. Failed setup and
incomplete runs (including a 49/50 run) are excluded.

The exact traces contain 51,984 indirect transfers and 1,687 entry hits.
All captured address point, slot and target triples matched the native
tables. Of 109 distinct site/target pairs, 31 lacked a static virtual edge.
All 31 targets have implementation records. The audit preserves observed
edges separately from static predictions. It does not establish state or
RNG parity.

Regenerate the [graph](graph.md) first. Run one game at a time from the
project root. Use fresh artifact names. The recorder requires the local
sibling arena, pinned assets and GDB with Python 3.11 or newer.

```sh
XP2_TRACE_NAME=trace-ancient gdb -nx -batch -x tools/trace_effects.py
C6_ARENA_NATIVE_NPC_AI=1 XP2_ERA=ERA_INFORMATION XP2_ROUNDS=10 \
  XP2_TRACE_NAME=trace-info gdb -nx -batch -x tools/trace_effects.py
python3 -B tools/effect_coverage.py ../c6-native-arena/artifacts/trace-{ancient,info}
```

The current recorder includes the expanded probe set for both eras.
Optionally pass `--perf HOST_STACKS --base XP2_LOAD_BASE` with output from
`perf script --no-inline --pid HOST_PID -F comm,pid,ip,dso` and the matching
offset-zero XP2 executable mapping. The sampled run used
`perf record -e cycles:u -c 900000 --call-graph dwarf,8192` around the
arena benchmark. Hardware branch stack sampling was unavailable.

Under `target/graph`, inspect `runtime_dispatch.tsv` for exact evidence,
`runtime_samples.tsv` for optional stack counts, `runtime_siblings.tsv`
for same-slot candidates, `runtime_dlc.tsv` for their XML links,
`runtime_catalog.tsv` for recursive rule dependencies and
`runtime_scenarios.tsv` for additional rule types per scenario.
