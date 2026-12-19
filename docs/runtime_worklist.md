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

The queue follows the [settled scope](pending_scope.md#settled-decisions).
The generator reads `target/graph/pending_settled.tsv`, so run
`python3 -B tools/pending_settle.py` first. Leads that the settled scope
excludes go to `target/graph/runtime_review.tsv` as `settled-out`. Every
included address the evidence tiers did not reach is queued with `settled`
evidence. Its `example` column holds the settling rule and its `origin` column
the reach path. The settled tiers come last, ordered by strength of evidence:

| Tier | Settling rule |
| --- | --- |
| `settled-sampled` | Sampled or checked execution |
| `settled-npc` | Reached from NPC roots, including AI archive routines and AI helpers called by game code |
| `settled-gameplay` | Reachable from implemented gameplay, save-load factories and the `in` list |
| `settled-analyzer` | AI effect analyzers for types that the XP2 rules use |
| `settled-boundary` | UI or host functions that gameplay calls; keep the call, which may be a stub |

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

`major-garrison` covers only `CityBuild::DesiresGarrison` at `0x1fe0830`.
GNU objdump shows `PlotWanderNearCityMoves` saving `IsMajor()` at
`0x2199257` and branching at `0x2199393` straight to `0x219941f` for
non-majors. That skips the assigned-city lookup and the sole direct call
at `0x21993e4`. The other six graph tables above show no indirect use.
`IsMajor` at `0x2b315c0` compares the player level with `0x253718b0`
(full civilization). Keep the shared wander move and all other callees.

`major-explorers` covers `Military::AnalyzeExplorers` and its folded
lambda only through `AnalyzeForces`. Control polling dispatches the
off-turn listener bound at `0x2146097`. The barbarian branch at
`0x214a18f` skips force analysis. For city-states and Free Cities,
`IsMajor` at `0x214a3ba` is false and `0x214a3cb` jumps to
`0x214a89e`, past the sole call at `0x214a7e4`. The lambda at
`0x214d410` has one direct caller at `0x214bd3e`. Neither body has
another entry in the six indirect-use tables above. A war poll calls
`WarUpdateOps` at `0x21aaf48` after refreshing targets. It updates
active operations without rerunning force analysis. Keep the shared
force weights, Homeland destination search and naval patrol orders.

`major-emergency` covers only `Military::StartEmergencyOperation` at
`0x2147e70` and its two calls to `Operation::SetIsEmergency` at
`0x2148134` and `0x2148249`. The activation path gathers the player's
emergencies through `ContainsPlayerID` at `0x292ec57`. The diplomatic
listener checks membership at `0x20626d9`. Both exclude the target
(`0x2149dcb`, `0x2062713`) before the only starts at `0x2149eee` and
`0x20627cd`. Both invitation loops in `StartEmergency` and the one in
`ExpandEmergencyInvitees` iterate living majors (`0x292f7e1`, `0x292fa95`,
`0x2933681`). Neither callee appears in the six indirect-use tables.
Keep the shared activation, diplomacy and ordinary operation paths.

`lua-presentation` covers registered-only notification summary, expiry sum,
group, coordinate validity, visibility and icon queries, the grievance and
adjacency text builders, and visual replay at `0x2d312b0`. Check the
bindings in `lua_review.tsv` against the Base and DLC Lua files. These
getters have no identified gameplay script consumers. Notification expiry
checks and yield and grievance calculations remain separate. Keep the
manager's `RestoreVisualState` at `0x2d2f690`. For the local Play By Cloud
player its tail jump at `0x2d2f6e9` resolves through slot `+0x118` to
[`ProcessAutoActivate`](functions/decisions.tsv) at `0x2d2f5a0`.

## Observer visibility reports

The `visibility-output` disposition keeps five unvisited bodies in the audit.
`Game::Instance::InitializeVisualState` calls `Player::Instance::RestoreVisibility`
at `0x2661864` for each alive player. The player visits cities then units in
slot order. City replay sends `0x1d355e83` even for unknown visibility, walks
its district IDs, calls the empty build queue method and visits buildings.
A resolved district sends `0x28d6ebbe` for nonzero local state. Its second
caller is district visual replay at `0x2920a0c`, including after archive load.
Buildings prefer the construction plot over the stored signed location and
send `0x037a1bee` only for valid coordinates with nonzero state. Unit replay
at `0x2c299b0` reports visibility, damage, charges and activity.

The no-argument park overload at `0x2a07040` has no incoming edge in the
pinned graph. It calls the per-park reporter at `0x2a07073`. That overload
sends `0xd5243371` with observer state, coordinate and park ID at `0x2a06f71`.
These traversals read existing sight. No mutation, gameplay RNG draw or
gameplay subscriber was identified. Base and DLC Lua and XML searches found
city and district visibility listeners in UI files such as Expansion 2
`ui/citybanners/citybannermanager.lua`. No gameplay script entry was found.
Sight counts and discovery still belong to [unit sight](functions/unit_sight.tsv).
The filter checks the exact direct callers, address uses, observed calls and
Lua evidence. It keeps independent policy, script and sampling leads.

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

## Congress resolution target strings

`resolution-output` retains 64 virtual methods and three wrappers in
`runtime_accounting.tsv`. DWARF puts `Resolution::m_target` at `+0x208`
(`target/classes/types.jsonl`). The 16 subclasses of `ResolutionTarget`
in `bases.tsv` each implement four string slots. Compare GNU objdump for
the wrappers with `indirect.tsv` and `slots.tsv`. The call and three tail
jumps lack resolved targets in `virtual.tsv`.

| Slot | Resolution wrapper | Output path through Cache::Congress::Manager |
| --- | --- | --- |
| `+0x10` | `0x280cdc0` final target | GetResolutionSummary at `0x280baf0` |
| `+0x20` | `0x2c58420` possible strings | via `0x2c4d580` from GetPossibleResolutionTargets at `0x280ba50`, no further caller found |
| `+0x28` | `0x2c58440` possible UI strings | via `0x2c4d630` from GetPossibleResolutionTargetsForUI at `0x280baa0` |
| `+0x150` | `0x2c58460` chosen names by player | GetReviewItems and GetSingleReviewItem at `0x280c2c0` and `0x280c800` |

The plain string template at `0x2c58420` is outside the queue. For example,
District emits type keys at `0x2c5a170` and names at `0x2c5a230`. Player
uses civilization names at `0x2c58620` and formats IDs at `0x2c586e0`.
The cache Lua bindings GetResolutions, GetReview and GetPreviousVotesOnResolution
are at `0x27b6260`, `0x27b8b60` and `0x27b9f00`. Searching Base and DLC
Lua for these calls finds only XP2 UI code in `worldcongresspopup.lua`
and `citypanel_expansion2.lua`. The popup sorts labels but preserves the
original index (lines 904–945) and submits that index minus one (2248).

Keep the following gameplay paths eligible.

* `expansion2_congress.xml` defines 19 resolutions across 14 target kinds.
  For example, `WC_Validate_LuxuryBan` in `scripts/worldcongress.lua` supplies
  resource hashes. FindResolutionOptions at `0x2c56970` builds options
  through `+0x18`, exchanges hashes via `+0x140` and `+0x148` around the
  Lua processor at `0x2c56b63`. The `+0x20` call at `0x2c56b3a` is on Lua
  arguments, with the receiver returned at `0x2c56b29`.
* ResolutionAnalysis scores options via ValueManager at `0x202b31f` and
  `0x202b368`. CultureAi calls CongressSupport::FindTarget at `0x202e67b`.
  Both AI and player operation processing reach typed submission. For
  District, `SubmitResolutionDecisionFromUi` at `0x2039670` gets the typed
  vector via `0x204bb00` (slot `+0xe0`) and submits via `0x204be50`
  (`+0x50`). CalculateWinningPlayer and DidPlayerChooseWinningTarget read
  indices through `+0x158` and `+0x160` at `0x2c56f2c`, `0x2c58101`,
  `0x2c583ec` and `0x2c583fc`.

On regeneration, `resolution_strings` checks the pinned direct callers,
dispatch offsets, hierarchy, slot owners and pointer storage. It rejects
additional references, callbacks, member or virtual edges, probe hits and
matching gameplay script mentions. Only standalone unvisited access leads
without independent evidence qualify. This static check assumes external
human choices and cannot rule out unidentified indirect calls or dynamic
Lua lookups.

## Interface IDs and display strings

The pinned XP2 review found 36 standalone unvisited accessors. The worklist
keeps their individual RVAs and evidence in `runtime_accounting.tsv` under
three dispositions. They count as exclusions. No implementation credit or
change to whole-image classification follows from this screen.

### Interface GUIDs

`interface-guid` covers 22 static methods returning `Types::GUID`. See
`target/classes/methods.tsv` and the IEngineUtility1 declaration in
`target/classes/incomplete.jsonl`. GNU objdump shows two immediate loads
into RAX and RDX followed by return in each 21-byte body. Check
`INTERFACE_QUERIES` in [runtime_worklist.py](../tools/runtime_worklist.py)
against direct calls and vtable storage.

* For 21 IDs the only consumers compare the GUID with the requested one
  through `Types::operator==`. The exported wrappers expose QueryInterface
  in slot zero and Game::GetComponent at `0x2c86010` in slot `+0x28`.
  Game and Player also query component IDs. For example, CityCommands
  compares the ID at `0x2c7b2d9` and returns a counted interface or null.
  This excludes only the ID getter. Command validation and execution,
  including orders supplied by a human, remain in scope.
* IEngineUtility1 at `0x290bbc0` supplies the GUID for the host's slot-zero
  query at `0x290bab2`. SetEngineInterface at `0x2c7c9f0` supplies the host.
  Uninitialize clears EDI at `0x290c5b3` and bypasses the query. Keep
  SetEngineUtility and its downstream script and event setup eligible.

### Owner and deal labels

`owner-label` covers seven static CManager overloads listed in `OWNER_LABELS`.
They return a fallback or tail-call Player::Instance::GetName at `0x2b31a90`
or GetCivilizationAdjective at `0x2b31ad0`, both configuration strings.
Six have no incoming graph use. The unit pointer overload at `0x2c15960`
feeds only Lua UnitManager.GetOwnerName, which pushes the string at
`0x2ce509d`. Keep the separate adjective overloads at `0x286e590` and
`0x2c15a00` used by district combat and CondemnHeretic.

`deal-label` covers seven Deal::Item overrides of GetValueTypeNameID in
slot `+0x70`. The base implementation at `0x2c72550` retains its record.
The overrides write display keys, localized names or a fallback into the
caller's buffer. Captive tail-calls its `+0x68` spy name formatter. Lua
DealItem loads `+0x70` into R13 at `0x2caa666`, calls it at `0x2caa697`
and pushes the buffer at `0x2caa6c8`. The register call has no resolved
edge in `virtual.tsv`. In IsDealItemValid at `0x2aa948d` and `0x2aa97a2`
and Agreements::Enact at `0x2c6b555` and `0x2c6b5b6`, the same offset
acts on the parameter map returned by `+0x100` with key `0xc9f3bfe3`.
Keep those paths and typed value and subtype accessors eligible.

Searching Base and DLC Lua, XML and SQL for the four method names found
only GetValueTypeNameID in the Base and XP2 UI copies of
`diplomacydealview.lua`. XP2 sets the typed value before refreshing the
label (295–300), formats a city tooltip (2232–2237) and separately reads
the typed great work value (2505–2512).

On regeneration, `external_accessors` checks signatures, caller sets,
address-taking uses, vtable storage, indirect sites, Lua registrations,
gameplay mentions and probe evidence. Only isolated unvisited access rows
qualify. Independent NPC, sample candidate, expansion and Lua review paths
take precedence. This static review cannot rule out dynamic lookup or
unidentified indirect callers. It leaves RestoreVisibility methods that
can send reporting events and the notification RestoreVisualState path
that can auto-activate notifications eligible.

## Regenerate

Refresh the graph and runtime evidence inputs first. With the matching local
analysis artifacts available, run from the repository root:

~~~sh
python3 -B tools/unvisited.py
python3 -B tools/lua_scope.py
python3 -B tools/npc_scope.py
python3 -B tools/sampling.py
python3 -B tools/pending_settle.py
python3 -B tools/runtime_worklist.py
python3 -B tools/test_runtime_worklist.py
~~~

The runtime_worklist tool rewrites the TSV; the final command checks its
selection and row construction. The historical sampling notes preserve the
original snapshot and limitations. Do not use their old totals as a substitute
for this generated queue.
