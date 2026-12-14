# Harvest Resource and Remove Feature

[Function records](functions/harvest.tsv) cover the active XP2 handlers, legality,
city selection, scaling, map changes and resource visibility. Register
`GameCore::Unit::Operations::HarvestResource` and `GameCore::Unit::Operations::XP2::RemoveFeature` in
`Simulation::SkipTurn::Context::handlers` at the runtime IDs for the initialized game.
Both take empty requests. Bind the manager to the actor's movement, formation,
path and operation state. On success the handlers set the action flag and
leave removal to queue processing. A last-charge civilian enters delayed death.

## State and ordering

Use one [builder world](builder.md) and one [visibility manager](visibility.md)
for the same game. Supply the roster, initialized map, definition indices,
research trees and iteration order, city ownership, occupied city slots,
area IDs, deposit totals and land totals. The yield plot is authoritative
for checks. Keep the founding plot in sync for changes outside this module.
Supply resource harvest rows by resource index in definition order, using
yield hashes. Feature removal rows use resolved yield indices and read
removability from the founding world. Supply player bans, modifiers, planted
flags, optional layouts and impassability rules.

* Harvest requires a civilian formation, rejects a city on the actor's plot
  and tests ownership on the query plot. Visibility-only skips the first
  harvest row's technology check. The other gates include a raw resource,
  harvest rows, no improvement, park and fallout checks, and the player's
  prevention counter.
* Remove Feature accepts visibility-only after the actor and ownership checks.
  Full validation additionally rejects improvements, districts, missing or
  nonremovable features, protected parks, forbidden fallout, missing technology
  and chop bans. A planted feature remains removable.
* A resource is cleared before improvement revalidation or yield calculation.
  Deposit counts use one per plot. The visibility manager updates the revealed
  resource layer for alive players and the observer. Use `World::reveal`
  as the [resource builder](resource_reveal.md) for sight changes and research.
  Builder boosts and adjacency queries read this same live layer.
* Feature clearance changes the terrain and emits the new feature and the
  old feature. The XP2 operation signals the old feature again, then tests
  the added flag. A planted feature gives no yield. Last-charge combat units
  finish moves after removal even if embarked. Harvest omits this exception.
* Positive yields use the larger fraction completed across technologies and
  civics, cost progression model 1, then speed and a city percentage. Resource
  degradation precedes speed. Harvest reads the bonus from the owning city
  and skips all grants when it finds no recipient. Chopping uses the selected
  city for its bonus, passes nonpositive amounts through unchanged and totals
  every resolved row even if no city can receive it. The selection prefers
  the owning city and falls back to distance in recycled slot order.
* Production calls the live queue's `AddProgress`. Bind `queue.effects.rules_for`
  for a nonempty queue and supply completion data for buildings. Food calls
  `AddGrowth` with optional population effects. Gold, faith, science and
  culture update the live player. Bonus faith divides the percentage in Q8
  before multiplying, once per resource grant or once per combined chop.
  Both paths use the live [player religion](religion_modifiers.md)
  harvest modifier, even when a separate chop modifier is present.
  A positive extra-gold entry credits the entire chop total exactly once.

## Impassable plots

A change in either direction updates both plot views before the terrain
report. Only a transition to impassable runs cleanup. The optional
`became_impassable` observer runs at the start of cleanup. Bind the park
manager here or through the registered game component. Bind the route
manager to this builder and supply the portal removal call.
XP2 removes the park, resource, route and portals in that order.

The owning city resolves the district at the plot. A district at the
city location calls `destroy_city_and_move_capital` with false. Keep the
record alive and set the queue's delayed-death flag on destruction.
Other districts use `remove_district` and `dequeue_district` with the
original type. The wonder lookup still runs for a dying city. Supply
`wonder_at` for the city's building lookup or keep the live plot wonder
index synchronized. Surviving cities remove a snapshot of construction
indices with the queue's building work. Even a plot without a district
can lose its first matching zoning entry. Supply both district removal
callees and the optional completed-building subscriber.

Improvement removal precedes unit cleanup. Bind the game's
[unit lifetime manager](unit_lifetime.md) for occupied plots. The four
layer lists are copied individually in order, so an immediate destruction
can invalidate the current list and affect later snapshots. Missing and
delayed units are skipped. The Linux unit manager vtable relocation at
`0x3ab31b0` identifies slot `+0x70` as `DestroyUnit`. All four calls
pass false for delay.

## Evidence

The primary Linux evidence is under `c6-re/evidence/linux/` in
`builder-chop-{lifecycle,annotations,corrected-source,legality-source,dependencies-source}.json`
and `builder-chop-native-1.json`. The lifecycle selects the XP2 Start at
`0x2dc73b0` and inherited ObtainYield at `0x2da9050`. Additional call order,
integer widths and branches come from the local inventory and disassembly of
Linux XP2 with SHA-256
`a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`.

The [capture check](../tests/GameCore/Unit/Operations/HarvestResource.cpp) models the queued forest removal at
(19, 11) by owner 0, unit 196610 in
`c6-re/artifacts/native-small-builder-chop-1/action/`. Archived phases 1 and
4 show charges 3 → 2, remaining moves 512 → 0 in Q8, no delayed death and
unchanged synchronous gameplay RNG (seed 3017048674, 601 calls, zero resets
and locks). The archived rules give 20 base production, 77 technologies,
61 civics and 1000 escalation. With Mining acquired and no civics, the test
predicts 21 production or 5376 Q8 in an idle queue. A changed word in the
owner archive is consistent with that delta. Its identity as queue overflow
is inferred. This check constructs a minimal state from selected inputs and
does not decode the whole archive or reproduce setup.

Resource harvest, alternative yields, rejection, signal order, movement
exceptions and layout cases have synthetic tests. No new engine run was made.
Neither handler draws RNG directly. External subscribers can consume RNG.
Clearance uses the shared [feature setter](terrain.md). Impassable
cleanup has synthetic tests. Appeal updates, gameplay signals and completion
effects require host bindings. Localized reports and observer presentation
are omitted.
