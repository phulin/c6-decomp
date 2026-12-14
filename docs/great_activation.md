# Great Person activation

The [function records](functions/great_activation.tsv) and [direct tests](../tests/GameCore/Unit/GreatPerson/Activation.cpp) cover the Linux XP2 command, plot checks, Great Work placement and tile awards. Evidence comes from static disassembly of the pinned module in the [handoff](../HANDOFF.md) and the local inventory. The Great People point research under `c6-re` covers the upstream manager. I found no recorded activation trace there. The tests use synthetic definitions and a seeded game with a unit created by [GrantPerson](great_grants.md). No live engine comparison was run.

## Connecting the command

Bind `GreatActivation` to the same Great People, city world, unit roster, map and [Great Work culture](relics.md) that own the live state. Initialize the command manager, then call `ActivateGreatPerson::Register(manager, state)`. This replaces the handler at the existing runtime ID for hash `0x165502d8`. The standard request needs no parameters. Use `Manager::Execute` for the turn, queue, death and command checks. Direct `Start` assumes validation has succeeded.

Populate `actions` in individual collection order and `types` in unit collection order. City construction and removal maintain the listeners on the shared game signal. Keep the unit, city, definitions and traversed containers alive through synchronous calls. For a district, supply the live `DistrictWork` in `sites`. Its type, completion and pillage state are read on each check. The district replacement query defaults to identity when no player district manager is bound. The city plot's purchase record resolves its live queue and buildings. Great Works need a player view of the same buildings, city identity and game list.

## Validation

`CanStart` at `0x2d7c240` checks formation, plot, Great Person status, movement, unit definition, religion founding and friendly stacking before the component check. Preview can show an action with unmet requirements. An impassable tile, delayed death or exhaustion of both charges and works hides it. The unit command excludes founders. The component also serves [religion founding](found_religion.md) queries.

The definition check at `0x2c19aa0` collects failures, including the exact Q8 gold shortfall, even after an earlier requirement failed. An invalid coordinate bypasses this check. A valid coordinate with no plot fails. The static plot list at `0x2c1ae90` visits revealed plots in map order. It uses a positive maximum player instance count to select the founding branch. The unit check uses the unit definition's founding flag.

Several tests follow surprising native branches. Non-hostile territory requires another owner at peace. A district requirement accepts the original district or its replacement, complete and unpillaged. A current wonder or project is read from the owning city's queue. The nearby tags are alternatives within two tiles. The radius checks include the center, ignore negative distances and cap distances at eight. The enemy visitor at `0x2c1ba00` checks war even for civilians. The other radius visitor requires friendly land combat strength. Unit scans use layer zero.

## Execution and effects

The activation report precedes payment. Charged actions debit the optional whole gold cost in Q8, then spend one Great Person charge. Mode-specific action charges stay intact. A unit without positive charges instead attempts to create a Great Work, then checks for another uncreated work by this individual. That path skips payment even when the definition has a gold gate.

The reference list determines whether any works remain. Building slots are visited in stored order at the activation plot. Each vacant slot searches the global definitions in order for an uncreated work with a matching person hash and compatible object. The slot receives the next list index before the game appends the work. The city identity count follows the occupied slots. Theming and the creation report follow the append. `CanAddGreatWorkToTile` returns true when a work remains and no matching owned city resolves. `AddGreatWorkToTile` repeats the ownership lookup and makes no change in that case.

The activation signal at `0x2d7cf62` uses game signal offset `0x7c8`. The city subscribes at `0x2893a1d` through the callback at `0x2899800`. A positive expended-person tile modifier invokes `World::AcquirePlots` without the founding ring when the unit and purchased tile belong to that city and player. This applies on intermediate charges too. The direct test checks one gameplay draw for a one-candidate award, ownership and the city's acquired count. Ordinary activation and rejected requests consume no draws in these tests.

After the signal and visibility-dependent reports, a surviving unit finishes movement. The last charge or final work instead invokes delayed destruction, removing the unit from the map while retaining it in the roster. The base command report follows this transition.

## Limits

Supply the loaded rules, tags, extra map attributes, diplomacy, suzerain, resource visibility, experience eligibility, unit name and observer queries as needed. The common placement binding supplies the formation count. City awards require the existing border candidate and worker queries. Other activation subscribers, including individual-specific modifier execution, remain external through `activated`, which runs after the bound cities. Their relative subscription order has no trace here. Logging and localized command text are excluded. Gameplay failure fields are available through `ActivationResults`. Use a fresh result for independent queries.
