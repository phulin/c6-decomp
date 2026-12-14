# Live unit state

The [function records](functions/unit_state.tsv) cover 46 Linux XP2 addresses.
The [roster tests](../tests/GameCore/Unit/Instance.cpp), [modifier tests](../tests/GameCore/Unit/CombatModifiers.cpp)
and [upgrade tests](../tests/GameCore/Unit/Upgrade/Manager.cpp) use synthetic state. They exercise
the existing unit creation, map, movement, combat and ability stores.

## Ownership and lifetime

* A unit's resolved type is an index in the owning roster's definition
  collection. `InitializeDefinition` accepts an index or hash. A failed lookup
  replaces the index with −1, so the definition getter returns null.
  `InitializePostLoad` is the base IInstance call at `0x2c1c850`. The caller
  remains responsible for loading the unit and initializing the derived domain.
* The host binds `StartingGrants::experience` to a stable experience record for
  each live unit. The operation queue, location and religion component are
  borrowed from the roster. Moving the unit changes the coordinate observed
  through an existing reference. A layered coordinate owns its copy.
* `GetLocationLayer` searches the map for the owner and full unit ID at the
  current position. Its sentinel is −1, represented by `UINT32_MAX` in the
  layered coordinate. The virtual call in `0x2c1c790` resolves through the
  Unit::Instance relocation at `0x3ae5f90` to `IsKindOf(0)` at `0x2c26a90`.
  It always chooses the live map for this type. Cache objects are outside the
  gameplay model. `GetPlot` passes the raw axes to the map for normalization.
* The movement roster stores resolved formation IDs. The formation accessor
  follows this link, including a null result for detached members. A change
  to a unit's zone-of-control exemption reaches the formation during its next
  attribute refresh. Placement still takes its exertion flag from a supplied
  query, which can read the matching roster unit's `zoc` field.

## State changes

The ranged actor shares the roster's attack-after-moving flag. The separate
move-after-attacking counter adds a signed delta with 32-bit wrap and then
floors the result at zero. Attack range, air slots and class points wrap
without this floor. The wall abilities use independent tables keyed by
promotion class hash. Adding a 256th grant wraps the stored byte to zero
and retains membership. Removal erases a key only when decrement produces
zero. Terrain and feature writes require initialized definition indices.

Unit selection checks readiness, automation and cycling. The operation
handler's local-player selection check is a different function. Readiness
for automation only checks positive movement and an empty order queue.
The host supplies all decisions.

## Evidence

The field identities come from the supplied Linux unit archive schema in
`c6-re/config/linux/unit-archive-schema.json` and the initialization notes in
`c6-re/docs/linux-unit-live-initialization.md`. Each recorded entry was
checked against the pinned XP2 library and directly tested in C++. The
roster tests check that gameplay and map RNG remain unchanged. No game
process or live capture was used. The simulator models gameplay writes
without native archive dirty tracking or network synchronization.
