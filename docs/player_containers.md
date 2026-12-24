# Player city, district and unit lists

The Linux XP2 manager accessors borrow each player's existing city, district and unit rosters.

## Order and lifetime

The slot occupies the low sixteen bits of each ID. The upper half is the creation serial. The pinned binary adds evidence for traversal. In the city container, `0x2a5c640` searches from the allocated slot plus one and links the new entry before the next occupied slot. The const iterator starts at the linked head at `0x1fcda50`, follows the next link at `0x1fcd0e0` and compares against a null end. The local maps use the same ascending slot order and retain full IDs. A stale serial in a slot lookup can still resolve the current record.

* City activation reads the ordered map. Founding and removal also maintain the initializer's ID vector for its separate consumers. The city manager's water bonus enters the roster's growth inputs. Home continent and extra starting population enter placement.
* Counts by type and ID collection include units awaiting deletion. Technology updates skip pending deaths and refresh each surviving member's formation in traversal order, including repeated references. The settlement flag and the unit reset operation now share storage.
* District placement owns stable instances. Player creation and city destruction maintain this index, including recycled IDs. External loaders must keep this table and each city's district references consistent. The lifecycle functions reset the player table. Map, plot and city cleanup must be performed by the corresponding owners.

## Initialization and production

A unique district can remap a later base definition before it is visited. A subsequent exclusion blocks the unique entry and preserves the remapped base. Reset copies raw definition costs and clears district-specific modifier counts. City production bans belong to the city reset path.

District unlock rows accumulate in insertion order. A matching row unlocks zoning when the live player has that technology or civic. Creation grants save unit hashes and resolve the first matching district's grant against the current unit catalog.

City reset recycles all allocated slots and restarts the serial. It retains block capacity. Repeated project and district bans stack, remove matching orders only in cities with that item at the front and lift one occurrence at a time. Removing an incomplete district requires its placement manager.

A full cost update needs the training rules and live stats. Each unit definition's production cost is refreshed before its resource cost. Fixed-point percentage changes multiply by the single-precision constant at `0x2dfdb84` and floor to Q8 before signed accumulation.

## Evidence

The reconstruction uses the pinned Linux XP2 binary in [HANDOFF.md](../HANDOFF.md) and the local inventory.
