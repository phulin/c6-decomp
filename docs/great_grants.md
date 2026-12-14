# Great Person grants and patronage

[Function records](functions/great_grants.tsv) and [direct tests](../tests/GameCore/Game/GreatPeople/Grants.cpp) cover the Linux XP2 grant, spawn, guarantee and patronage paths. The evidence is static disassembly of the pinned Linux module in the [handoff](../HANDOFF.md), the local worklist and the fields described in `c6-re/docs/linux-player-great-people-points.md`. The tests use synthetic definitions and seeded gameplay draws. No engine comparison was made for these paths.

## Bindings

Set `GreatPeople::grants` to a `GreatGrants` borrowing the same era manager, [unit roster](starting_grants.md), map and definition collections used by the player. Initialize the treasury and faith managers, timeline slots, turn, gameplay RNG and class unit and district references first. Supply cities and districts in their separate player manager orders. Use live city populations, district work and plot views. Update views when ownership or container storage changes. Callbacks must keep active units, slots and definitions alive.

Land selection at `0x29d0a00` chooses the most populous city with the exact completed district. Ties favor the first city. Pillage state does not affect this test. Fallbacks are the capital and then the starting location. Sea selection requires a district definition, a plot accepting domain mask 1 and an attached city. Internal districts are skipped. Among military sea districts the largest city wins, again with the first tie. Otherwise the last eligible plot wins. The sea path has no district completion check or capital fallback. Both paths require the class district reference.

## Direct creation and shared events

The [additional function records](functions/great_birth.tsv) cover the pinned Linux XP2 disassembly. The player wire research identifies the saved points fields. No direct creation trace was available. These tests use synthetic definitions, rosters, placements, quest and research state.

`CreatePerson` at `0x29d3060` accepts a player, an individual index or hash, and the requested tile. Index resolution at `0x29581b0` tries an unsigned collection index first. A key above `0x7ff` can then match an `Individual::hash`. Insertion at `0x22d8075` uses lower bound, so the newest equal hash wins. Recruitment calls the same resolver at `0x29cfa06`.

Bind `GreatGrants::lifetime` to the same roster or register that roster's unit manager in the game. Direct creation allocates an unplaced unit, sets the individual, class and charges, then validates the requested location. A zero placement result calls the unit manager at slot `+0x70` with delay false. Relocation `0x3ab31b0` identifies `DestroyUnit` at `0x26af000`. This releases the roster and formation slots. The initialization and charge events have already fired. The post-placement signal does not fire on failure. A missing lifetime binding on that path is a host error.

On success both direct creation and grants dispatch `unit_initialized` with a null city, followed by `great_person_created`. A grant updates history between those signals. Direct creation keeps movement, skips the timeline, points, guarantees and replacement draws, and supplies yield −1 and percent zero. Its listeners can consume gameplay RNG. The seeded test starts at 3, consumes four draws for an ordinary grant with boosts, then consumes one additional inspiration draw on direct creation, ending at `0xd08e6fac`.

* Era initialization connects the live unit to award type 17. Bind the initialized Great People manager to `GameCore::Quests::Manager::people` before quest initialization for live class quest completion and cancellation. The isolated era and quest signals remain available for stand-alone tests. Deliver each event once.
* Call `GameplayEvents::BindGreatPeople` with the manager and supply the matching `Source::great_person_birth` rows in the effect owner rules. Keep the existing passive flag consistent with those rows. The handler at `0x23e50c0` takes the signal's individual, resolves modifier definitions in ID order and attaches them to the primary unit object. The [unit requirement](unit_requirements.md) reads the unit's actual class.
* `Simulation::History::OnGreatPersonCreated` takes the grant binding and a moment callback. Keep the returned signal handle for teardown. The handler uses the unit's individual definition, requires its era and a class eligible for the timeline, then checks for at least 50 percent patronage by faith or gold. Otherwise it compares the world and individual eras by chronology. The moment carries the current owner, unit location and the individual's collection index under `0xe6d72764`.
* Game component registration exposes the same manager to readers and writers. Historical recipient lookup stops at the first matching individual. The era count accepts −1 as the wildcard era and compares the player exactly. Neither query checks active claims.

## Grant order

`GrantPerson` at `0x29cfb30` writes the recipient and turn before checking definitions and spawn viability. Failure at either check leaves those writes in the slot. Slot `+0x58` of the unit manager dispatch at `0x29cfc2f` resolves through relocation `0x3ab3198` to `InitUnit` at `0x26aef20`. It receives a unit index and an invalid location. The class, individual and Great Person charges are set before placement. The separate mode-specific action charges on the unit remain intact.

The placement result is discarded. An allocated but unplaced unit can therefore be granted. Patronage finishes movement before the creation signal. Ordinary recruitment and free awards keep movement. The grant advances the timeline before dispatching the granted signal. An award rolled outside the present timeline goes straight into history. The AI event is skipped for a passive person with a valid era whose chronology plus one reaches the player's era index. The unit report and timeline report precede another guarantee check.

`CheckGuarantees` at `0x29cf630` copies and clears its list. Nested grants see entries restored so far. A prior recipient satisfies a general guarantee. An era-specific guarantee still applies. An available class waits until the timeline count equals the cap. An unavailable class can roll from the first era, bypassing map limits, unless the configured start makes religion obsolete and the unit founds a religion. Failed awards stay pending. A failed spawn can still have consumed the selection draw.

## Payment

Gold costs 200 plus 15 per missing whole point. Faith costs 150 plus 10 per missing point. The shortfall uses floored points including free points. The discount fraction is truncated to Q8 before multiplication. The integer discount is floored and the final price has a minimum of one. A current claimant cannot patronize the claimed person. The payment check uses the full Q8 balance and a separate prohibition flag for each currency.

After a successful grant the player spends whole stored points, keeping free points and the fractional remainder. A positive refund uses the full recruitment cost. Points change before the gold or faith debit. The granted signal includes the yield and the whole percentage of recruitment cost covered by patronage, with Q8 division before multiplication by 100. The tests use representable Q8 costs.

## Boundaries

Definitions, tags including `CLASS_ALL_ERAS`, birth modifier query results, start-era religion obsolescence and map attributes are supplied. Creation and placement inherit the [starting grants](starting_grants.md) limitations. The game dispatches [earned boosts](great_people.md) before the optional granted observer. Subscriber order follows registration. Additional subscribers, AI choices, unresolved modifier effects and logging remain external. [Activation](great_activation.md) uses a separate operation. The older isolated recruitment and spawn callbacks remain available without a grant binding. The host can call `CheckGuarantees` from world and era events.
