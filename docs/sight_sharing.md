# Shared map visibility

The manager changes both existing sight and the reference lists used by later `ChangeVisibilityCount` calls. The lower-level `Instance` operations only change references.

## Grant and blocker transitions

All four manager mutators return false on every path. A grant or blocker with an invalid endpoint has no effect. The first reference and the last removal change the layers once. Intermediate changes only update the reference count. A blocked grant still changes the list. Reporting block `0x5a9a0329` surrounds the plot scan for unblocked grant changes. Blockers do not open a reporting block.

| Transition | Work in increasing plot index order |
|---|---|
| Grant | Discover plots known to the source, add positive own sight, update newly discovered resources, add positive own detection, propagate and view |
| Withdraw grant | Subtract positive own sight and detection with a lower bound of zero, propagate, retain discovery |
| Block | Subtract positive own sight only, propagate and retain discovery |
| Unblock | Discover newly known plots, add current positive own sight, update newly discovered resources, propagate and view |

The source's combined state determines what is known. Its own counts determine what stays visible. Blocking leaves existing detection in place even though later changes skip the blocked recipient. On withdrawal of detection, positive detection before subtraction is enough to request mask 128 when ordinary visibility is unchanged.

Only the enabled local observer receives propagation. Shared messages use origin -1 and range 0. A sight gain uses mask 255 and visits the visible plot. A discovery without sight can send a detection refresh first, then mask 255 with the first-discovery flag clear. Its visitor receives that flag set. For this path the grant passes state 0 at `0x2bc436f`, while unblocking passes the current revealed state at `0x2bc4dce`.

`RecalculateOutgoingVisibility` visits every valid ever-alive source, including eliminated players. Its first pass repeatedly clears the combined hidden layer only. Its second pass adds signed own sight and detection once per unblocked recipient, including the source. It neither discovers plots nor dispatches effects. Calling it twice accumulates ordinary counts again.

## Teams and alliances

The stock alliance modifier keeps its owner's shared reference. The all-alliances player modifier accepts the resolved `ShareVis` argument and writes the inverse on removal. That flag feeds the existing `SetIsAllied` transition.

## Evidence

Research began with `c6-re/docs/linux-city-range-attack-notification.md` on combined visibility and `c6-re/docs/linux-diplomacy-meeting.md` on diplomatic access.
