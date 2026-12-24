# Great Person grants and patronage

The evidence is static disassembly of the pinned Linux module in the [handoff](../HANDOFF.md), the local worklist and the fields described in `c6-re/docs/linux-player-great-people-points.md`.

## Game state

Update views when ownership or container storage changes. Callbacks must keep active units, slots and definitions alive.

Land selection at `0x29d0a00` chooses the most populous city with the exact completed district. Ties favor the first city. Fallbacks are the capital and then the starting location. Sea selection requires a district definition, a plot accepting domain mask 1 and an attached city. Internal districts are skipped. Among military sea districts the largest city wins, again with the first tie. Otherwise the last eligible plot wins. The sea path has no district completion check or capital fallback. Both paths require the class district reference.

## Direct creation and shared events

The [additional function records](functions/great_birth.tsv) cover the pinned Linux XP2 disassembly. The player wire research identifies the saved points fields. No direct creation trace was available.

`CreatePerson` at `0x29d3060` accepts a player, an individual index or hash, and the requested tile. Index resolution at `0x29581b0` tries an unsigned collection index first. A key above `0x7ff` can then match an `Individual::hash`. Insertion at `0x22d8075` uses lower bound, so the newest equal hash wins. Recruitment calls the same resolver at `0x29cfa06`.

Relocation `0x3ab31b0` identifies `DestroyUnit` at `0x26af000`. This releases the roster and formation slots. The initialization and charge events have already fired. The post-placement signal does not fire on failure.

On success both direct creation and grants dispatch `unit_initialized` with a null city, followed by `great_person_created`. A grant updates history between those signals.

* Era initialization connects the live unit to award type 17. The isolated era and quest signals remain available for stand-alone tests. Deliver each event once.
* The handler at `0x23e50c0` takes the signal's individual, resolves modifier definitions in ID order and attaches them to the primary unit object. The [unit requirement](unit_requirements.md) reads the unit's actual class.
* The handler uses the unit's individual definition, requires its era and a class eligible for the timeline, then checks for at least 50 percent patronage by faith or gold. Otherwise it compares the world and individual eras by chronology. The moment carries the current owner, unit location and the individual's collection index under `0xe6d72764`.
* Game component registration exposes the same manager to readers and writers. Historical recipient lookup stops at the first matching individual. The era count accepts −1 as the wildcard era and compares the player exactly. Neither query checks active claims.

## Grant order

`GrantPerson` at `0x29cfb30` writes the recipient and turn before checking definitions and spawn viability. Failure at either check leaves those writes in the slot. Slot `+0x58` of the unit manager dispatch at `0x29cfc2f` resolves through relocation `0x3ab3198` to `InitUnit` at `0x26aef20`. It receives a unit index and an invalid location. The class, individual and Great Person charges are set before placement. The separate mode-specific action charges on the unit remain intact.

The placement result is discarded. An allocated but unplaced unit can therefore be granted. Patronage finishes movement before the creation signal. Ordinary recruitment and free awards keep movement. The grant advances the timeline before dispatching the granted signal. An award rolled outside the present timeline goes straight into history. The AI event is skipped for a passive person with a valid era whose chronology plus one reaches the player's era index. The unit report and timeline report precede another guarantee check.

`CheckGuarantees` at `0x29cf630` copies and clears its list. Nested grants see entries restored so far. A prior recipient satisfies a general guarantee. An era-specific guarantee still applies. An available class waits until the timeline count equals the cap. An unavailable class can roll from the first era, bypassing map limits, unless the configured start makes religion obsolete and the unit founds a religion. A failed spawn can still have consumed the selection draw.

## Payment

Gold costs 200 plus 15 per missing whole point. Faith costs 150 plus 10 per missing point. The shortfall uses floored points including free points. The discount fraction is truncated to Q8 before multiplication. The integer discount is floored and the final price has a minimum of one. A current claimant cannot patronize the claimed person.

After a successful grant the player spends whole stored points, keeping free points and the fractional remainder. A positive refund uses the full recruitment cost. Points change before the gold or faith debit. The granted signal includes the yield and the whole percentage of recruitment cost covered by patronage, with Q8 division before multiplication by 100.

## Boundaries

Creation and placement inherit the [starting grants](starting_grants.md) limitations. The game dispatches [earned boosts](great_people.md) before the optional granted observer. Subscriber order follows registration. [Activation](great_activation.md) uses a separate operation.
