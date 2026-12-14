# Shared map visibility

The [manager](../src/GameCore/Map/Player/Visibility/Sharing.cpp) changes sight on an initialized map. Give it the same map dimensions and player allocation order as the [visibility instances](visibility.md). The manager changes both existing sight and the reference lists used by later `ChangeVisibilityCount` calls. The lower-level `Instance` operations only change references.

## Grant and blocker transitions

All four manager mutators return false on every path. A grant or blocker with an invalid endpoint has no effect. The first reference and the last removal change the layers once. Intermediate changes only update the reference count. A blocked grant still changes the list. Reporting block `0x5a9a0329` surrounds the plot scan for unblocked grant changes. Blockers do not open a reporting block.

| Transition | Work in increasing plot index order |
|---|---|
| Grant | Discover plots known to the source, add positive own sight, update newly discovered resources, add positive own detection, propagate and view |
| Withdraw grant | Subtract positive own sight and detection with a lower bound of zero, propagate, retain discovery |
| Block | Subtract positive own sight only, propagate and retain discovery |
| Unblock | Discover newly known plots, add current positive own sight, update newly discovered resources, propagate and view |

The source's combined state determines what is known. Its own counts determine what stays visible. The gain test uses the full sum before storage as signed 16 bits. Blocking leaves existing detection in place even though later changes skip the blocked recipient. On withdrawal of detection, positive detection before subtraction is enough to request mask 128 when ordinary visibility is unchanged.

Only the enabled local observer receives propagation. Shared messages use origin -1 and range 0. A sight gain uses mask 255 and visits the visible plot. A discovery without sight can send a detection refresh first, then mask 255 with the first-discovery flag clear. Its visitor receives that flag set. For this path the grant passes state 0 at `0x2bc436f`, while unblocking passes the current revealed state at `0x2bc4dce`. Host callbacks for reporting, resource updates, propagation and viewing contents run synchronously. Keep the roster and map stable during traversal.

`RecalculateOutgoingVisibility` visits every valid ever-alive source, including eliminated players. Its first pass repeatedly clears the combined hidden layer only. Its second pass adds signed own sight and detection once per unblocked recipient, including the source. It neither discovers plots nor dispatches effects. Calling it twice accumulates ordinary counts again. For archive recovery the host must supply the starting layer state.

## Teams and alliances

Bind `Discovery::contacts` and `RelationEffects::sight` to run permanent alliances and visibility rechecks in team initialization. The [integration test](../tests/GameCore/Player/Discovery.cpp) checks existing and newly unblocked discovery and two independent diplomatic visibility levels.

With these bindings absent, the [team test](../tests/GameCore/Map/Player/Visibility/Sharing.cpp) connects `Initializer::InitializeTeams` through the existing effects interfaces. Route each `Step::permanent_alliance` to `DiplomaticRelations::SetPermanentAlliance` with the current turn. Bind `RelationEffects::visibility` to the two grant mutators in the direction supplied. When the game setting `allies_share_visibility` is enabled, each permanent alliance call grants both directions. The initializer calls it twice per pair. The result is two references per direction and a single contribution of sight. The rechecks that follow update diplomatic access separately.

The stock alliance modifier keeps its owner's shared reference. Pass the live relation table on each application and removal. Both paths call `GetAlliesShareVisFlag`. This script flag is separate from the game setting controlling permanent alliances. The all-alliances player modifier accepts the resolved `ShareVis` argument and writes the inverse on removal. That flag feeds the existing `SetIsAllied` transition. Script dispatch, argument parsing, and registration of diplomacy and modifier callbacks remain host work.

## Evidence

The [records](functions/sight_sharing.tsv) cover 21 Linux XP2 addresses with direct C++ tests. Research began with `c6-re/docs/linux-city-range-attack-notification.md` on combined visibility and `c6-re/docs/linux-diplomacy-meeting.md` on diplomatic access. The worklist and the pinned Steam build 15296837 symbol table, debug types and instruction paths supplied the branches, widths and call order. The tests use synthetic maps and player state and check that the team scenario consumes no gameplay or map RNG. No engine comparison was run for this component.
