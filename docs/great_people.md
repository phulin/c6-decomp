# Great People points and the timeline

The Linux XP2 player activation at `0x2ba0b60` calls `GreatPeoplePoints::DoTurn` at `0x2ba0c11`, after religion. The [function records](functions/great_people.tsv) identify the callees and tests. The reconstruction uses the pinned Linux XP2 executable from the [handoff](../HANDOFF.md), the local inventory and the saved field types in `c6-re/docs/linux-player-great-people-points.md`. The stock purchase divisor and per-person yield cap come from the Base global parameters. Expansion 2 supplies the faith rate.

## Player activation

Bind a `GreatPeoplePoints` to the game and one player after loading the class and yield definitions. The player borrows city views in manager order. District plot indexes use the city's plot numbering. Building placement and pillage state come from `CityBuildings`. The caller supplies resolved happiness, level permission, government bonus, traits and class-to-pseudo-yield mapping.

* The city pass skips unfinished and pillaged districts. Every matching district row contributes its adjuster and a whole-point scaled base. A class-specific Q8 change applies once per district even without a matching base row.
* The citizen term at `0x2b11fa0` uses `GetPlotWorkers` plus `GetPlotForcedWorkers`. The former calls `GetPlotIndexWorkers` through `0x286f450`. That count already includes forced workers. The test deliberately gives a district one ordinary worker and one forced worker and expects three contributions.
* The city percentage scales the subtotal before the AI cache write. A second city pass adds happiness modifiers. The player bonus loses its fractional part, then a positive player percentage is converted to a Q8 fraction before multiplication. An excluded class returns zero without updating the AI cache. The cached path has no exclusion test.
* Each class stores its new earnings before the change signal. A player unable to earn skips the entire loop and retains prior earnings. Free points affect queries for every class. They do not enter the stored total or its change signal. Debits clamp the stored total at zero, including after a player loses eligibility.
* Religion can read `GetFaithFromUnusedGreatPeoplePoints` before this pass. It sums prior earnings for classes the player cannot earn, without requiring a spawn location, and converts a positive sum to Q8 faith. Earned-person yield percentages and score both use `game.past`.

## Effects and player events

The [effect records](functions/great_effects.tsv) follow the pinned Linux XP2 module. The caller supplies the argument processor's resolved indexes and signed Q8 amounts. Bind a `CityView::record` for the city's bonus and shared happiness rows and a `District::instance` for the district's live point counters and completion and pillage state. The city view still supplies the current happiness level, worker index and building and citizen views. The unit effects use the same counters as [melee combat](melee_operations.md) and Great Person grants.

* At `0x2352b10`, an omitted yield defaults to index zero. The effect floors the amount to a whole percentage and converts it back to Q8 on application and removal. The yield bonus scales with the owner's entries in the shared timeline.
* The flat points, point percentage, refund and patronage effects return false even when they change the manager. The district effect retains fractional Q8 values for a specific class. With no class, applying and removing a fractional amount can leave a minus-one adjuster or multiplier because each signed delta is floored separately.
* City happiness rows require at least one positive amount for insertion. Removal at `0x2897d40` requires a negative amount. During the rebuild an equal amount discards a row, while equality on happiness, yield or person class discards the rest of the list. Removing a positive Great Person happiness effect passes the original amount and therefore leaves its row in place.
* `Initialize` sets the archive ID for component 28, then resets the class and yield tables. `Uninitialize` clears those tables and the resource changes, retaining scalars, earned boosts and blocked classes until reset. Set `Player::plot_player` to share the [plot yield](plot_yield.md) resource modifier vector. Archive synchronization and save loading are external.

Supply `GreatPeople::projects` from the production catalog and `project_rules` in project reference order. The [player listener](player_events.md) receives the project index and city ID. The city lookup uses the player's city roster or the supplied city views. At `0x2b131b0`, a completed, unpillaged prerequisite district with a plot adds the player's property `0x27be6039` per building there, including pillaged buildings. A missing city or district leaves the base percentage at 100. Only progression model 1 escalates the whole result, using the greater of technology and civic completion. Each row adds to current earnings before changing the stored total. This can leave a positive earning when the player cannot receive the credit.

The game signal after a [grant](great_grants.md) reaches each registered player's upkeep. At `0x2b13610` the listener copies matching boosts in registration order using the unit's class. At `0x2b134e0` it compares the current unit owner with the listener for each row. OtherPlayers selects foreign grants exclusively. Every qualifying row requests a single earliest-era technology or civic boost with source 2, using the game RNG. The next row rebuilds the candidate pool. Changes to registrations during an award affect later signals.

The new [effect](../tests/great_effects.cpp), [grant](../tests/great_grants.cpp), [unit](../tests/unit_modifiers.cpp) and [project](../tests/player_events.cpp) checks use synthetic state. For seed 3 the grant test expects one replacement draw, two technology draws and one foreign inspiration draw, ending at `0xa078995f`. These expectations come from static control flow and the reconstructed RNG. No live comparison ran for the new effects.

## Claims and replacements

Supply one `present` slot per class in collection order, a matching `past.timeline`, and `alive` in player manager order. Historical records used for candidate selection need full individual and era fields. Older two-field score fixtures only support counting by class and recipient. The world manager owns the initialized flag. Its initialization callback can call `InitializeTimeline(false)` and its lapsed-claims callback can call `CheckLapsedClaims()`.

Eligibility checks availability, civilization and leader exclusions, per-player maximum, optional spawn viability, competing claims and prior rejections. Recruitment compares floored points with the stored cost. The change subscriber checks all claimants and compares full Q8 totals. Equal totals retain the first player. Only a change by the winning player triggers the claim. A human claim stays open. An AI immediately tries recruitment. The grant must succeed before spending points and applying the refund.

Passing a claim records the rejection before the points debit and lowers the cost afterward. The next eligible claimant can be a different player. With no remaining eligible player the timeline retires that entry. The native replacement at `0x29d00f0` compacts rejections and discards the returned end iterator, leaving the tail in the vector.

Candidate search walks eras by chronology. One nonempty choice consumes one gameplay draw even for a singleton. Exhaustion consumes none. When the world has advanced beyond its starting era, a later person's cost compounds once per era step, each time using 30 percent times the full distance. The two-era test increases 101 to 161 and then 257 before speed adjustment and rounding to a purchase multiple.

## Evidence and boundaries

[Direct tests](../tests/great_people.cpp) exercise synthetic definitions, ordered state changes, rejected calls, shared score history and seeded RNG states. There is no live comparison of this component. The observation hook for point changes precedes the built-in claim subscriber. Ordering relative to other subscribers is unverified.

Use resolved collection indexes and valid definition rows. Hash resolution, save loading, localized explanations and AI planning remain external. Bind [Great Person grants](great_grants.md) for spawn selection, guaranteed awards, unit creation and patronage with gold or faith. Without a live binding, supply `has_spawn_location` and `grant_person` for isolated recruitment. Bind `gameplay` before rolling candidates. Missing grant or RNG dependencies raise an error when needed.
