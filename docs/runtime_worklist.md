# XP2 simulation worklist

The current queue is [runtime_worklist.tsv](runtime_worklist.tsv), generated
from the address audit, runtime and callback evidence, scripts, rules and
current function markers. The `scaffold` column describes how the generator
located each candidate.

* `pending` pairs the source and test stub markers.
* `partial` links a partial function record to a tagged C++ definition. The
  test column points to the recorded C++ test file if present. These functions
  remain pending in the [address audit](classification.md). See the
  [tree execution records](functions/tree_execution.tsv) for examples.
* `missing` means the generator found neither kind of source home. Search the
  function records and source tree before adding a definition.

A row is a lead to inspect. Check the
live caller, actor type, mode, registration and existing implementation before
extending the simulator.
Keep major-civilization policy and orders external.

Use the TSV as the current queue. Counts in the original
[sampling and expansion analysis](sampling.md),
[runtime audit](runtime_effects.md) and [NPC analysis](npc.md) describe their
recorded inputs and revisions; they are historical snapshots, not current
pending-function totals.

## Inspect a row

The first columns identify its tier, area, RVA, owner and method. Evidence,
probe counts, source, test and related RVAs follow. Probe hits can overlap, and
a recorded path does not prove that every descendant or branch executed.

~~~sh
rg -n '0x206d490' docs/runtime_worklist.tsv
rg 'XP2 .* 0x206d490' include src tests
python3 -B tools/xp2.py 0x206d490
~~~

Consult [NPC evidence](npc.md#autonomous-barbarians-and-city-states),
[callback evidence](runtime_effects.md), and the [whole-image accounting](classification.md)
for the limits of each signal. Runtime reachability, rule data, registrations
and address classification answer different questions; none alone proves
gameplay equivalence.

## NPC move and Lua review

[Startup triggers](runtime_triggers.tsv) cover the move indices, list setup
and controller registrations that a walk starting at turn callbacks misses.
Check `GlobalAi::Initialize` at `0x20f6b10` and `InitializeAiSystems` at
`0x2b30cd0`, including clan conversion at `0x2637ca1`. Homeland and Tactical
register `DoTurn` at `0x2135086` and `0x2195cf5`. The post-load references
in `npc_roots.tsv` point to the same functions.

To reproduce the list check, open the pinned `gameplay.sqlite` under
`c6-re/artifacts/linux-rules/mod-activation-xp2-constructor-final-1` or
`c6-re/artifacts/stock-city-state-opening-yields.VhPUEu/rules`. Both give
the following memberships. Follow `CivilizationLeaders` through
`Leaders.InheritFrom` and `LeaderTraits` as in the
[query factory](../src/GameCore/AI/Lists/Factory.cpp). All 30 city-state
leaders inherit the minor lists. Free Cities has its own pair. At `0x20fb0d0`
and `0x20fb0f0` barbarians always use the first marked leader, other
ever-alive players use the configured leader ID. Neither the civilization
trait query nor the agenda query adds any moves.

~~~sql
SELECT l.LeaderType, l.AgendaType, l.System, l.ListType, i.Item
FROM AiLists l JOIN AiFavoredItems i USING (ListType)
JOIN AllowedMoves m ON m.AllowedMoveType = i.Item
WHERE l.System IN ('Tactics', 'Homeland') ORDER BY l.ListType, i.rowid;
~~~

| Owner | Homeland | Tactics |
| --- | --- | --- |
| City-state | First Turn Settler, Move to Safety, Promotion, Builder Outside Ring, End Turn | Support Formation, three attack priorities, Move to Safety, Attack Civilians, Promotion, Make Military Formation, Heal, Chase Target, Wander Near City |
| Barbarian | Plunder Trader, Move to Safety, Explore Land, End Turn | Barbarian Rampage, three attack priorities, Defend Camps, Attack Civilians, Plunder Trader, Coastal Raid, both pillages, Move to Safety, Chase Target, Wander Near Camp |
| Free Cities | End Turn | Three attack priorities, Move to Safety, Wander Near Camp |

Compare base `tactics.xml`, both expansions' `expansion1_leaders.xml` and
`expansion2_ai.xml` (Rock Band Move for Default Homeland). Pirates and
Red Death (`civroyalescenario`) assign their alternate lists to full civs.
`portugal_units_mode.xml` adds Zombie Horde Attack for barbarians. Keep
that handler even when checking a catalog without the mode. A missing
index and a disabled move can both be −1 at `0x21967a0`. The handler
checks the zombie unit AI index at `0x219bdf4`.

For the exact exclusions in [runtime_worklist.py](../tools/runtime_worklist.py),
compare `InitializeIndices` at `0x1fc8d99` with the two `AssignMoves` bodies
at `0x2135640` and `0x2196510`. Both handlers start at −1 and use
[the favored item callbacks](functions/ai_move_lists.tsv). The query ignores
the Homeland and Tactical flags, so Make Military Formation remains a minor
tactic. Cross-check `direct.tsv`, `references.tsv`, `callbacks.tsv`, `members.tsv`,
`pointers.tsv`, `slots.tsv` and `virtual.tsv` before dropping a helper.
For example, support formation also calls `0x219fa50` at `0x219b848`.
Only the two-argument move-to-plot overload at `0x219c9d0` is exclusive
to the camp attack and hut branches.

`runtime_accounting.tsv` retains the reviewed owners and folded addresses.
`unconfigured-npc-move` requires the reviewed dispatcher edge on every
candidate path. `major-agenda` covers only the two move listeners and
`MoveList::Modify`. Historical and random agenda assignment iterate alive
majors at `0x29f6d1c` and `0x29f7480`. Even the civic event's player ID
only filters this loop at `0x29f74ca`. Recheck these decisions for custom
leader assignments, changed rules or additional callers.

`lua-presentation` covers registered-only notification summary, expiry sum,
group, coordinate validity, visibility and icon queries, the grievance and
adjacency text builders, and visual replay at `0x2d312b0`. Check the
bindings in `lua_review.tsv` against the Base and DLC Lua files. These
getters have no identified gameplay script consumers. Notification expiry
checks and yield and grievance calculations remain separate. Keep the
manager's `RestoreVisualState` at `0x2d2f690`. For the local Play By Cloud
player its tail jump at `0x2d2f6e9` resolves through slot `+0x118` to
[`ProcessAutoActivate`](functions/decisions.tsv) at `0x2d2f5a0`.

## Reflection constructors used by the output cache

The `cache-reflection` disposition in `runtime_accounting.tsv` retains 22
unvisited constructor leads. The pinned graph shows these uses of the
reflected values. The underlying game objects and registration code remain
eligible for review.

| Reflected values | Variants | Cache evidence |
| --- | --- | --- |
| Emergency Constants1, DynamicData1 and Status1 | default, copy, move | EmergencyInfoCache constructors at `0x272ed90`, `0x272b310` and `0x272a740` feed cache values, including Fill at `0x272cce0` and Lua queries at `0x2782560` and `0x27841a0` |
| DiplomaticRelations Constants1 | copy, move | Fill at `0x27471a0` |
| GameGreatPeople TimelineEntry1 | default, copy, move | Fill at `0x2757be0`, Update and timeline getters |
| GameHistoryManager Moment1 | default, copy, move | Fill at `0x275dd80`, Update, values assignment and event stream MomentEntry at `0x2761000` |
| GameNationalParks ParkData1 | default, copy, move | Fill at `0x2764220` and Update |
| GameReligion ReligionEntry1 | copy, move | Fill at `0x2766d10`, Update and GetReligions |

To reproduce the check, start with `REFLECTION_CTORS` in
[runtime_worklist.py](../tools/runtime_worklist.py). In `target/graph/direct.tsv`
follow each target back to **all** sources, including tail calls. Stop at the
17 reviewed `CACHE_CONSUMERS` marked excluded output in `scope.tsv`. This
visits 60 EASTL helpers along the way. For example, the TimelineEntry1 copy
at `0x2758650` has five callers, including push_back at `0x2758280` from
Fill. Check all 99 addresses against the target columns of `references.tsv`,
`pointers.tsv`, `callbacks.tsv`, `members.tsv`, `slots.tsv` and `virtual.tsv`.
None appears there. The generator repeats these checks and keeps a lead
when a caller is unknown, a dispatch probe hits, or an independent NPC,
Lua, sampling or expansion path exists. This static screen cannot resolve
unidentified indirect calls.

## Regenerate

Refresh the graph and runtime evidence inputs first. With the matching local
analysis artifacts available, run from the repository root:

~~~sh
python3 -B tools/unvisited.py
python3 -B tools/lua_scope.py
python3 -B tools/npc_scope.py
python3 -B tools/sampling.py
python3 -B tools/runtime_worklist.py
python3 -B tools/test_runtime_worklist.py
~~~

The runtime_worklist tool rewrites the TSV; the final command checks its
selection and row construction. The historical sampling notes preserve the
original snapshot and limitations. Do not use their old totals as a substitute
for this generated queue.
