# Movement and placement rules

The [function records](functions/placement_rules.tsv) link the Linux XP2
addresses to their tests. Evidence comes from the pinned library, the
vtable slots identified in `c6-re/evidence/linux/district-siege-source.json`
and the shore callback described in `c6-re/docs/linux-shore-session.md`.
The new tests use synthetic state. No live comparison was run.

## Movement and arrival

The [capture](coastal_raid.md) retreat search walks the owner's live district
slots. Supply the district manager on the initialized player and keep
city plots and [placement queries](starting_grants.md) aligned. The search
skips the current location, foreign ownership and all districts belonging
to the excluded city. Domain zero permits non-city districts too.
Only exact placement success qualifies. Equal distances retain the first
valid candidate. An unbound district list yields no retreat.

The default map layer uses hashes 0xe2be9ece and 0x2373daa6 before
checking the CLASS_RELIGIOUS_ALL tag. Synthetic definitions may still
specify a nonzero layer. Set the component's loaded version before
`InitializePostLoad`. Version zero migrates tagged units from layer 0
to 3 in map order, preserving the order of each cell's snapshot.
The caller supplies the loaded state. These rules do not read a save.

Construct `GameCore::Rules::Placement::Instance` with a live unit lifetime manager,
operation effects and plot yields on one map. Call `Bind` to install its
two arrival listeners and the [founding](found_city.md) expulsion callback.
Keep the component alive while these bindings are active.

* Positive deferred spread charges trigger a six-direction search.
  Each adjacent natural wonder grants the current deferred amount.
  The report precedes subtraction and the next check rereads the balance.
* Barbarian arrivals check cities in alive player and city slot order.
  Within two plots the city records the turn before sending its notice.
  The next notice is eligible ten turns later.

## Expulsion

Bind `operations` to the unit's live operation manager, with its formation,
cache and movement services. Supply team friendship for territory checks,
and connect `try_rebase` to the owner's [aircraft manager](functions/rebase.tsv).
Notification delivery is optional. Keep formation members and lookup
objects valid during a call.

Each selected layer uses its own occupant snapshot. Unpaired non-air
units go first. Paired units and aircraft follow if still present at the
original location. The alternate placement result moves the formation,
clears orders and wakes the subject. Invalid aircraft try a unit parent
with a valid location before the fallback rebase. Failure action 1
requests delayed death. City expulsion snapshots purchased plots in
descending map index order before it attempts any moves.

The [direct tests](../tests/GameCore/Rules/Placement/Instance.cpp) check layer counts,
first-match ties, callback order, redirected and failed expulsion,
city cooldowns and unchanged gameplay and map RNG.
