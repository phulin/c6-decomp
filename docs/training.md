# City unit creation

The [function records](functions/training.tsv) cover 15 distinct Linux XP2
addresses, all implemented. The city manager at `0x28b9740`
uses the same [unit roster and map](starting_grants.md) as starting grants.

## Binding the city

Set `UnitTraining::creation` on the [production queue](production.md) to a
`CityTraining` for the current owner, city ID and center. Bind the owner's
[statistics](stats.md) with its player pointer, definition table and counts.
Use the same collection indices, combat, domain and speed in the grants and
training catalogs. The queue now borrows a mutable player cost cache.
The ordinary training and [purchase](purchase.md) paths both pass the city
center and disable player replacement. District completion enables it and
uses formation zero. An explicit district grant handler still takes priority.
Omitting the binding keeps the existing creation and purchase callbacks.

* Initialize the placement map, grant player, terrain queries, prior occupants
  and formation locations. Supply the city's districts in order. Their military
  domains may use the definition name or the existing resolved integer.
  Bind the [founding world](found_city.md) for coastal and city-domain checks.
  Without it, supply `coastal` and the purchase's `center_allows_domain_zero`.
* For aircraft, bind `TrainingDistricts` with one key per plot and the current
  [district records](improvement_capture.md) grouped by valid player. Supply
  the same `ObjectPairing` used for rebase. Keep district keys, state and
  spans current across ownership, completion and capacity changes.
* Religious units read the queue's city religion, then the explicit training
  binding if the queue has none. A bound founding world can supply the
  city's religion by owner and ID, and the game religion manager. The
  [unit religion](religious_units.md) setter takes the training or game
  manager's `religion_hashes` in definition order. Without this lookup,
  use resolved collection indices. A positive extra promotion
  count on that same city religion becomes stored unit promotions. Supply the ordered prerequisite buildings for
  archaeologists, using −1 for unresolved references. Bind subscribers
  without invalidating the active objects, district traversal or definitions.

## Native ordering

The call sites at `0x2858c75`, `0x2821187` and `0x28592a3` distinguish the
three paths. The unit purchase handler uses the city's location even when
the decoded command has its own coordinate.

1. Resolve an optional replacement, then the definition. A positive combat
   value enables the military district pass. Every qualifying district
   replaces the current destination. The code checks occupation twice for
   a matching military domain. Fallout and pillage checks apply to the
   district type. A missing district ends the type lookup at 0x288535f,
   but the outer loop skips that entry and continues. A nonstackable
   unit scans all residents on its layer using the low 16 bits of each
   slot ID to look up the current unit.
   If blocked, the original coordinate wins only when clear and, for
   domain zero, the city passes `IsCoastalLand(-1)`. Otherwise the blocked
   district stays selected. Purchase admission separately uses the city's
   domain permission, which can come from a completed military district
   or a sea-valid city center. Pillage does not remove this permission.
2. A unit tracking religion first tries city majority, then founder religion,
   then the majority of owned cities. Failure exits before allocation.
   Creation calls the hero manager even when a religion was found.
   Its predicate at `0x2658c00` always returns false on this build, so only
   units tracking religion run the second district pass. A blocked holy
   district immediately restores the requested coordinate. A later
   district may override it. Reject an invalid final coordinate.
3. The city passes the type hash and originating city to the parameter
   overload of InitUnit with an invalid initial location. The grant's
   `game_unit` signal receives the city ID before placement. Assigning a
   changed corps or army reports the event before its signal. Air units
   can attach to a completed district with positive air slots. At 0x28b9da6
   the definition's tracking flag is read again. If a subscriber enabled
   tracking after religion selection, creation returns null and leaves
   the new unit unplaced. Religious promotions, archaeology home city
   and the first resolved prerequisite building follow. Changing the
   building replaces its subscription.
4. Call placement with validation and ignore its result. A rejection can
   leave a live unplaced unit. Dispatch the city creation signal when the
   owner is at most 63 and differs from −1. Record statistics and recompute
   the cost, even after failed placement. Queue completion runs its own
   signals afterward. Purchases normally finish movement before reporting.
5. The jump table at `0x2f69bf4` selects historical constructed count for
   models 0 and 2, the greater research percentage for model 1 and current
   standard units excluding levies and pending deaths for model 6. Model 6
   reads a fresh roster view including the new unit. Other models use the
   base cost. Speed scaling precedes the cache write in every case.

## Evidence and limits

The disassembly and local inventory edges use the pinned Linux XP2 library
with SHA-256 prefix `a0b6611f45ed28fa`. The two archived Scout regressions in
`CheckScout` use these roots under `c6-re/artifacts`.

| Action | Capture directory | Component prefix | Remaining movement Q8 |
| --- | --- | --- | ---: |
| Training | `linux-city-scout/frozen-5963fb92/source/artifacts/native-city-scout-2/action` | `city-builder-completed` | 768 |
| Gold purchase | `linux-small-city-purchase/frozen-0042aa54/source/artifacts/native-small-city-purchase-2/action` | `city-purchase-completed` | 0 |

Both selected states have player-zero slots 65536 and 131073. Both completed
states add `-unit-0-196610.bin` and `-formation-0-196610.bin`. In these
specific version 28 unit records, offsets 4, 8, 28, 32 and 49 give ID 196610,
hash `0x6f961899`, coordinates (18, 11) and formation 196610. The version 1
formation records give ID at 4, location at 8 and 12, moves at 20, domain 2
at 24 and one member at 48 and 52. The selected and completed random
components are byte-identical for both actions. The test checks gameplay
seed 3017048674, 601 calls, zero resets and synchronous byte 1. The lock
count stays at its supplied zero and is absent from the serialized RNG.
The training amounts come from `city-batch.jsonl`. The purchase balance and
admission sequence come from `c6-re/evidence/linux/city-purchase-native-50818.json`.

The initial two roster slots, definition views and placement queries are
supplied. These checks compare selected fields only. The other cases use
synthetic inputs, including the single gameplay draw for a named archaeologist.
No engine ran. Keep the training and grant catalogs aligned. The city uses
the training definition's hash when provided and otherwise reads the grant
definition's hash. The live player manager must have allocated the owner.
Synthetic fixtures without a player manager supply the grant roster.
Placement and component subscriptions depend on their bindings. The caller
maintains external turn and stats views. Subscribers may draw RNG.
