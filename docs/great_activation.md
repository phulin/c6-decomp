# Great Person activation

Evidence comes from static disassembly of the pinned module in the [handoff](../HANDOFF.md) and the local inventory. The Great People point research under `c6-re` covers the upstream manager. I found no recorded activation trace there.

## Connecting the command

This replaces the handler at the existing runtime ID for hash `0x165502d8`. The standard request needs no parameters.

City construction and removal maintain the listeners on the shared game signal. Great Works need a player view of the same buildings, city identity and game list.

## Validation

`CanStart` at `0x2d7c240` checks formation, plot, Great Person status, movement, unit definition, religion founding and friendly stacking before the component check. Preview can show an action with unmet requirements. An impassable tile, delayed death or exhaustion of both charges and works hides it. The unit command excludes founders. The component also serves [religion founding](found_religion.md) queries.

The definition check at `0x2c19aa0` collects failures, including the exact Q8 gold shortfall, even after an earlier requirement failed. An invalid coordinate bypasses this check. A valid coordinate with no plot fails. The static plot list at `0x2c1ae90` visits revealed plots in map order. It uses a positive maximum player instance count to select the founding branch.

Non-hostile territory requires another owner at peace. A district requirement accepts the original district or its replacement, complete and unpillaged. A current wonder or project is read from the owning city's queue. The nearby tags are alternatives within two tiles. The enemy visitor at `0x2c1ba00` checks war even for civilians. The other radius visitor requires friendly land combat strength. Unit scans use layer zero.

## Execution and effects

The activation report precedes payment. Charged actions debit the optional whole gold cost in Q8, then spend one Great Person charge. Mode-specific action charges stay intact. A unit without positive charges instead attempts to create a Great Work, then checks for another uncreated work by this individual. That path skips payment even when the definition has a gold gate.

The reference list determines whether any works remain. Building slots are visited in stored order at the activation plot. Each vacant slot searches the global definitions in order for an uncreated work with a matching person hash and compatible object. The slot receives the next list index before the game appends the work. The city identity count follows the occupied slots. Theming and the creation report follow the append. `CanAddGreatWorkToTile` returns true when a work remains and no matching owned city resolves. `AddGreatWorkToTile` repeats the ownership lookup and makes no change in that case.

The activation signal at `0x2d7cf62` uses game signal offset `0x7c8`. The city subscribes at `0x2893a1d` through the callback at `0x2899800`. A positive expended-person tile modifier invokes `World::AcquirePlots` without the founding ring when the unit and purchased tile belong to that city and player. This applies on intermediate charges too.

After the signal and visibility-dependent reports, a surviving unit finishes movement. The last charge or final work instead invokes delayed destruction, removing the unit from the map while retaining it in the roster. The base command report follows this transition.
