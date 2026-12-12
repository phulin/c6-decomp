# Great People points and the timeline

The Linux XP2 player activation at `0x2ba0b60` calls `GreatPeoplePoints::DoTurn` at `0x2ba0c11`, after religion. The [function records](functions/great_people.tsv) identify the callees and tests. The reconstruction uses the pinned Linux XP2 executable from the [handoff](../HANDOFF.md), the local inventory and the saved field types in `c6-re/docs/linux-player-great-people-points.md`. The stock purchase divisor and per-person yield cap come from the Base global parameters. Expansion 2 supplies the faith rate.

## Player activation

Bind a `GreatPeoplePoints` to the game and one player after loading the class and yield definitions. The player borrows city views in manager order. District plot indexes use the city's plot numbering. Building placement and pillage state come from `CityBuildings`. The caller supplies resolved happiness, level permission, government bonus, traits and class-to-pseudo-yield mapping.

* The city pass skips unfinished and pillaged districts. Every matching district row contributes its adjuster and a whole-point scaled base. A class-specific Q8 change applies once per district even without a matching base row.
* The citizen term at `0x2b11fa0` uses `GetPlotWorkers` plus `GetPlotForcedWorkers`. The former calls `GetPlotIndexWorkers` through `0x286f450`. That count already includes forced workers. The test deliberately gives a district one ordinary worker and one forced worker and expects three contributions.
* The city percentage scales the subtotal before the AI cache write. A second city pass adds happiness modifiers. The player bonus loses its fractional part, then a positive player percentage is converted to a Q8 fraction before multiplication. An excluded class returns zero without updating the AI cache. The cached path has no exclusion test.
* Each class stores its new earnings before the change signal. A player unable to earn skips the entire loop and retains prior earnings. Free points affect queries for every class. They do not enter the stored total or its change signal. Debits clamp the stored total at zero, including after a player loses eligibility.
* Religion can read `GetFaithFromUnusedGreatPeoplePoints` before this pass. It sums prior earnings for classes the player cannot earn, without requiring a spawn location, and converts a positive sum to Q8 faith. Earned-person yield percentages and score both use `game.past`.

## Claims and replacements

Supply one `present` slot per class in collection order, a matching `past.timeline`, and `alive` in player manager order. Historical records used for candidate selection need full individual and era fields. Older two-field score fixtures only support counting by class and recipient. The world manager owns the initialized flag. Its initialization callback can call `InitializeTimeline(false)` and its lapsed-claims callback can call `CheckLapsedClaims()`.

Eligibility checks availability, civilization and leader exclusions, per-player maximum, optional spawn viability, competing claims and prior rejections. Recruitment compares floored points with the stored cost. The change subscriber checks all claimants and compares full Q8 totals. Equal totals retain the first player. Only a change by the winning player triggers the claim. A human claim stays open. An AI immediately tries recruitment. The grant must succeed before spending points and applying the refund.

Passing a claim records the rejection before the points debit and lowers the cost afterward. The next eligible claimant can be a different player. With no remaining eligible player the timeline retires that entry. The native replacement at `0x29d00f0` compacts rejections and discards the returned end iterator, leaving the tail in the vector.

Candidate search walks eras by chronology. One nonempty choice consumes one gameplay draw even for a singleton. Exhaustion consumes none. When the world has advanced beyond its starting era, a later person's cost compounds once per era step, each time using 30 percent times the full distance. The two-era test increases 101 to 161 and then 257 before speed adjustment and rounding to a purchase multiple.

## Evidence and boundaries

[Direct tests](../tests/great_people.cpp) exercise synthetic definitions, ordered state changes, rejected calls, shared score history and seeded RNG states. There is no live comparison of this component. The observation hook for point changes precedes the built-in claim subscriber. Ordering relative to other subscribers is unverified.

Use resolved collection indexes and valid definition rows. Hash resolution, save loading, localized explanations, AI planning, spawn search and guarantee processing remain external. Bind `has_spawn_location` for individual eligibility. The supplied `grant_person` owns unit creation, placement, side effects and timeline advancement. It can call `RemoveAndReplacePerson`. Bind `gameplay` before rolling candidates. Missing grant or RNG dependencies raise an error when needed. Patronage and spending gold or faith are outside this path.
