# Great People points and the timeline

The Linux XP2 player activation at `0x2ba0b60` calls `GreatPeoplePoints::DoTurn` at `0x2ba0c11`, after religion. The [function records](functions/great_people.tsv) identify the callees and tests. The reconstruction uses the pinned Linux XP2 executable from the [handoff](../HANDOFF.md), the local inventory and the saved field types in `c6-re/docs/linux-player-great-people-points.md`. The stock purchase divisor and per-person yield cap come from the Base global parameters.

The game timeline constructor at `0x29ce530` sets archive ID `0x7ffff` for player −1, object 0 and component type 7. The four lists and three listener handles start empty. Reset populates the class slots.

The class and era collections must use the same indices as the references.

## Player activation

* The city pass skips unfinished and pillaged districts. Every matching district row contributes its adjuster and a whole-point scaled base. A class-specific Q8 change applies once per district even without a matching base row.
* The citizen term at `0x2b11fa0` uses `GetPlotWorkers` plus `GetPlotForcedWorkers`. The former calls `GetPlotIndexWorkers` through `0x286f450`. That count already includes forced workers.
* The city percentage scales the subtotal before the AI cache write. A second city pass adds happiness modifiers. The player bonus loses its fractional part, then a positive player percentage is converted to a Q8 fraction before multiplication. An excluded class returns zero without updating the AI cache. The cached path has no exclusion test.
* Each class stores its new earnings before the change signal. A player unable to earn skips the entire loop and retains prior earnings. Free points affect queries for every class. They do not enter the stored total or its change signal. Debits clamp the stored total at zero, including after a player loses eligibility.
* Earned-person yield percentages and score both use `game.past`.

## Effects and player events

The [effect records](functions/great_effects.tsv) follow the pinned Linux XP2 module. The unit effects use the same counters as [melee combat](melee_operations.md) and Great Person grants.

* At `0x2352b10`, an omitted yield defaults to index zero. The effect floors the amount to a whole percentage and converts it back to Q8 on application and removal. The yield bonus scales with the owner's entries in the shared timeline.
* The flat points, point percentage, refund and patronage effects return false even when they change the manager. The district effect retains fractional Q8 values for a specific class. With no class, applying and removing a fractional amount can leave a minus-one adjuster or multiplier because each signed delta is floored separately.
* City happiness rows require at least one positive amount for insertion. Removal at `0x2897d40` requires a negative amount. During the rebuild an equal amount discards a row, while equality on happiness, yield or person class discards the rest of the list. Removing a positive Great Person happiness effect passes the original amount and therefore leaves its row in place.
* `Initialize` sets the archive ID for component 28, then resets the class and yield tables. `Uninitialize` clears those tables and the resource changes, retaining scalars, earned boosts and blocked classes until reset.

At `0x2b131b0`, a completed, unpillaged prerequisite district with a plot adds the player's property `0x27be6039` per building there, including pillaged buildings. A missing city or district leaves the base percentage at 100. Only progression model 1 escalates the whole result, using the greater of technology and civic completion. Each row adds to current earnings before changing the stored total. This can leave a positive earning when the player cannot receive the credit.

The game signal after a [grant](great_grants.md) reaches each registered player's upkeep. At `0x2b13610` the listener copies matching boosts in registration order using the unit's class. At `0x2b134e0` it compares the current unit owner with the listener for each row. OtherPlayers selects foreign grants exclusively. Every qualifying row requests a single earliest-era technology or civic boost with source 2, using the game RNG. The next row rebuilds the candidate pool. Changes to registrations during an award affect later signals.

## Claims and replacements

At `0x29ce8c0` initialization sets the parent and gameplay RNG, resets state, subscribes to events and calls the logging function. Reset clears history, rejections and guarantees. It installs one empty slot per class with a cost of INT32_MAX and clears the timeline flag. The next turn rolls the timeline.

At `0x29ce8e0` the manager listens for player point changes, then checks for the `GameEras` component. With it, a world era change checks guarantees for all players. Otherwise each player era change checks that player alone. Reset keeps the subscriptions. Shutdown resets the manager before unsubscribing.

Eligibility checks availability, civilization and leader exclusions, per-player maximum, optional spawn viability, competing claims and prior rejections. Recruitment compares floored points with the stored cost. The change subscriber checks all claimants and compares full Q8 totals. Equal totals retain the first player. Only a change by the winning player triggers the claim. A human claim stays open. An AI immediately tries recruitment. The grant must succeed before spending points and applying the refund.

Passing a claim records the rejection before the points debit and lowers the cost afterward. The next eligible claimant can be a different player. With no remaining eligible player the timeline retires that entry. The native replacement at `0x29d00f0` compacts rejections and discards the returned end iterator, leaving the tail in the vector.

Candidate search walks eras by chronology. One nonempty choice consumes one gameplay draw even for a singleton. Exhaustion consumes none. When the world has advanced beyond its starting era, a later person's cost compounds once per era step, each time using 30 percent times the full distance.

## Evidence

Missing grant or RNG dependencies raise an error when needed.
