# Great Person grants and patronage

[Function records](functions/great_grants.tsv) and [direct tests](../tests/great_grants.cpp) cover the Linux XP2 grant, spawn, guarantee and patronage paths. The evidence is static disassembly of the pinned Linux module in the [handoff](../HANDOFF.md), the local worklist and the fields described in `c6-re/docs/linux-player-great-people-points.md`. The tests use synthetic definitions and seeded gameplay draws. No engine comparison was made for these paths.

## Bindings

Set `GreatPeople::grants` to a `GreatGrants` borrowing the same era manager, [unit roster](starting_grants.md), map and definition collections used by the player. Initialize the treasury and faith managers, timeline slots, turn, gameplay RNG and class unit and district references first. Supply cities and districts in their separate player manager orders. Use live city populations, district work and plot views. Update views when ownership or container storage changes. Callbacks must keep active units, slots and definitions alive.

Land selection at `0x29d0a00` chooses the most populous city with the exact completed district. Ties favor the first city. Pillage state does not affect this test. Fallbacks are the capital and then the starting location. Sea selection requires a district definition, a plot accepting domain mask 1 and an attached city. Internal districts are skipped. Among military sea districts the largest city wins, again with the first tie. Otherwise the last eligible plot wins. The sea path has no district completion check or capital fallback. Both paths require the class district reference.

## Grant order

`GrantPerson` at `0x29cfb30` writes the recipient and turn before checking definitions and spawn viability. Failure at either check leaves those writes in the slot. Slot `+0x58` of the unit manager dispatch at `0x29cfc2f` resolves through relocation `0x3ab3198` to `InitUnit` at `0x26aef20`. It receives a unit index and an invalid location. The class, individual and Great Person charges are set before placement. The separate mode-specific action charges on the unit remain intact.

The placement result is discarded. An allocated but unplaced unit can therefore be granted. Patronage finishes movement before the creation signal. Ordinary recruitment and free awards keep movement. The grant advances the timeline before dispatching the granted signal. An award rolled outside the present timeline goes straight into history. The AI event is skipped for a passive person with a valid era whose chronology plus one reaches the player's era index. The unit report and timeline report precede another guarantee check.

`CheckGuarantees` at `0x29cf630` copies and clears its list. Nested grants see entries restored so far. A prior recipient satisfies a general guarantee. An era-specific guarantee still applies. An available class waits until the timeline count equals the cap. An unavailable class can roll from the first era, bypassing map limits, unless the configured start makes religion obsolete and the unit founds a religion. Failed awards stay pending. A failed spawn can still have consumed the selection draw.

## Payment

Gold costs 200 plus 15 per missing whole point. Faith costs 150 plus 10 per missing point. The shortfall uses floored points including free points. The discount fraction is truncated to Q8 before multiplication. The integer discount is floored and the final price has a minimum of one. A current claimant cannot patronize the claimed person. The payment check uses the full Q8 balance and a separate prohibition flag for each currency.

After a successful grant the player spends whole stored points, keeping free points and the fractional remainder. A positive refund uses the full recruitment cost. Points change before the gold or faith debit. The granted signal includes the yield and the whole percentage of recruitment cost covered by patronage, with Q8 division before multiplication by 100. The tests use representable Q8 costs.

## Boundaries

Definitions, tags including `CLASS_ALL_ERAS`, birth modifier query results, start-era religion obsolescence and map attributes are supplied. Creation and placement inherit the [starting grants](starting_grants.md) limitations. The game dispatches [earned boosts](great_people.md) before the optional granted observer. Other event subscribers, AI choices, modifier execution and logging remain external. [Activation](great_activation.md) uses a separate operation. The older isolated recruitment and spawn callbacks remain available without a grant binding. The host can call `CheckGuarantees` from world and era events.
