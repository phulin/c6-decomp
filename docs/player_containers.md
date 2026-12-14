# Player city, district and unit lists

The Linux XP2 manager accessors borrow each player's existing city, district and unit rosters. The [address records](functions/player_containers.tsv) list the direct tests and supplied inputs.

## Order and lifetime

The slot occupies the low sixteen bits of each ID. The upper half is the creation serial. The supplied Linux notes in `c6-re/docs/linux-city-district-state.md` and `linux-world-state.md` establish the lookup contract. The pinned binary adds evidence for traversal. In the city container, `0x2a5c640` searches from the allocated slot plus one and links the new entry before the next occupied slot. The const iterator starts at the linked head at `0x1fcda50`, follows the next link at `0x1fcd0e0` and compares against a null end. The local maps use the same ascending slot order and retain full IDs. At most one live record may occupy a slot. A stale serial in a slot lookup can still resolve the current record.

* Attach a `Simulation::CityTransfer::Roster` to expose the live managers through the [player accessors](../src/GameCore/Player/Instance.cpp). City activation reads the ordered map. Founding and removal also maintain the initializer's ID vector for its separate consumers. The city manager's water bonus enters the roster's growth inputs. Home continent and extra starting population enter placement.
* GrantPlayer owns the units. Counts by type and ID collection include units awaiting deletion. Technology updates skip pending deaths and refresh each surviving member's formation in traversal order, including repeated references. The settlement flag and the unit reset operation now share storage.
* District placement owns stable instances. The district manager borrows pointers keyed by full ID. Player creation and city destruction maintain this index, including recycled IDs. External loaders must keep this table and each city's district references consistent. The lifecycle functions reset the player table. Map, plot and city cleanup must be performed by the corresponding owners.

## Initialization and production

`Simulation::Initialization::DistrictManager` binds the production manager to its owner. Supply configured civilization and leader traits and one trait row per district in definition order. A unique district can remap a later base definition before it is visited. A subsequent exclusion blocks the unique entry and preserves the remapped base. Reset copies raw definition costs and clears district-specific modifier counts. City production bans belong to the city reset path.

District unlock rows accumulate in insertion order. A matching row unlocks zoning when the live player has that technology or civic. A host query may supply this check. Creation grants save unit hashes and resolve the first matching district's grant against the current unit catalog. Standalone production fixtures without a roster supply resolved indices.

`Simulation::CityTransfer::CityRules` binds the city production managers and receives a host lock subscription. The caller owns signal delivery and external views. Uninitialize before releasing live managers or their callbacks. Refresh external views after a reset. City reset recycles all allocated slots and restarts the serial. It retains block capacity. Repeated project and district bans stack, remove matching orders only in cities with that item at the front and lift one occurrence at a time. Bind the project production ban query to `IsProjectProductionBanned` alongside any building checks. Removing an incomplete district requires its placement manager.

`Simulation::Initialization::UnitManager` shares modifier fields with GrantPlayer. A full cost update needs the training rules and live stats. Each unit definition's production cost is refreshed before its resource cost. Fixed-point percentage changes multiply by the single-precision constant at `0x2dfdb84` and floor to Q8 before signed accumulation.

## Evidence

[City transfer](../tests/GameCore/City/Transfer.cpp), [founding](../tests/GameCore/City/Founding.cpp) and [training](../tests/GameCore/City/Training.cpp) use synthetic player state. They cover slot reuse, empty output, delayed deaths, alternate unlocks, repeated bans, district destruction, archive IDs, signal order, signed overflow and RNG counters. The reconstruction uses the pinned Linux XP2 binary in [HANDOFF.md](../HANDOFF.md) and the local inventory. No live engine comparison was run for these methods. Native archive dirty tracking, external signal implementations and automated lifecycle dispatch are outside these tests.
