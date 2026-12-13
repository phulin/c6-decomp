# Diplomatic requirements

The [function records](functions/diplomatic_requirements.tsv) map the
five requirement types and callbacks to the Linux XP2 build. The supplied
`game_update_requirement_changed.rs` and `opinion_subject_graph_inputs.rs`
identify the border requirement and its argument defaults. The two religion
queries use the same founder and majority rules as city conversions.
The direct tests use synthetic game state and supplied observation lists.
No engine replay ran.

## Observations

Bind the observer's known camps and unit observations through
`DiplomaticConditions`. The caller supplies these lists and the unit
definition flags. The simulator evaluates the rules without choosing orders.

* PlayerCivilized counts every camp and city pair within the specified
  distance. A single match switches the score from the positive cleared
  camp term to the negative ignored camp term. Both comparisons are strict.
* NearCultureBorder uses the two stored coordinates directly in the hex
  traversal and the map query. It excludes trade units, spies, formation
  class 2 and observations with an unsigned age above two. Each group of
  four qualifying units on the subject's territory contributes one.
  Other qualifying units count individually. A recent liberation incursion
  suppresses the check. Meeting the threshold updates the border promise.
  Supply a nonnegative radius. The local guard rejects negative radii to
  avoid an unsigned traversal rollover.

## Event bindings

Use the same city conversion and treaty signals as the other diplomatic
checks. Forward friendship termination separately. Information sharing
checks friendship, incoming open borders, and delegations and embassies
in both directions. A score of two meets neither the high nor low test.

The grievance test requires a shared leaf for its weak turn subscription.
It checks every living major the observer has met. A modifier of either
sign disqualifies the subject. The religion comparison prefers each player's
founded religion, then the majority across their cities. A conversion event
refreshes it only when the recipient is one of those two players.
