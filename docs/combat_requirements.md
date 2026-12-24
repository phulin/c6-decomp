# Proposed combat and result requirements

[Function records](functions/combat_requirements.tsv) cover the Linux XP2
leaves, their type names, attacker plot listeners, and the prerequisite era
lookup. Static evidence comes from the pinned XP2
library identified in the [handoff](../HANDOFF.md). The prior research in
`c6-re/docs/linux-combat-proposal-unit-on-coast.md` identifies the proposal
as a plot subject.
No gameplay RNG call appeared in the inspected routines.

## Inputs and lifetimes

The optional promotion class getter at `0x1fe5290` can return null.

## Behavior

* At `0x2374960` the attacker's current plot comes from its unit or
  district. Movement events match the attacking unit's full component ID.
  Improvement events at `0x23745e0` and `0x23748c0` compare against the
  subject's plot index before retesting the attacker's tile. The defense check also
  listens to pillage and repair. Its integer threshold includes equality.
* Most constants write AlwaysMet or NeverMet. The player religion
  comparison at `0x237b540` writes Met or NotMet. It prefers each player's
  founded religion and falls back to a majority of cities. Both religions
  must exist. The religious alliance check at `0x23b4910` compares the
  outside unit's religion to both founded religions and writes Met or
  NeverMet. The alliance war check at `0x23af985` skips a defending unit
  when no attacking unit exists.
* The age check rejects an unknown age string. Free City and barbarian
  checks reject unsupported subjects. The barbarian check accepts a results
  subject as well as a proposal. For the era minimum XP2 reads
  `MinimumEraType`, selects the prerequisite with the greater chronology
  and compares its collection index to the minimum. A tie favors technology.
  A missing era fails even for a unit that belongs to all eras.
* At `0x23b6d20` the opposing live unit must be dead. At `0x23b4a90`
  the first unit with lethal recorded damage wins, checking the defender
  first. Only that result filter groups Free Cities with barbarians.
  The death filter and barbarian comparison read [member snapshots](combat_results.md).
  Their owner checks survive a transfer of the corresponding unit or district.
