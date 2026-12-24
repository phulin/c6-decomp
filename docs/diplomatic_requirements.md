# Diplomatic requirements

The [function records](functions/diplomatic_requirements.tsv) map the
five requirement types and callbacks to the Linux XP2 build.

## Observations

* PlayerCivilized counts every camp and city pair within the specified
  distance. A single match switches the score from the positive cleared
  camp term to the negative ignored camp term. Both comparisons are strict.
* NearCultureBorder uses the two stored coordinates directly in the hex
  traversal and the map query. It excludes trade units, spies, formation
  class 2 and observations with an unsigned age above two. Each group of
  four qualifying units on the subject's territory contributes one.
  Other qualifying units count individually. Meeting the threshold updates the border promise. The local guard rejects negative radii to
  avoid an unsigned traversal rollover.

## Events

Information sharing
checks friendship, incoming open borders, and delegations and embassies
in both directions. A score of two meets neither the high nor low test.

A modifier of either
sign disqualifies the subject. The religion comparison prefers each player's
founded religion, then the majority across their cities. A conversion event
refreshes it only when the recipient is one of those two players.
