# Espionage on player activation

The [Linux XP2 worklist](inventory.md) traces the call from player activation at `0x2ba0c88`. The existing Linux research and samples identify this path but give no turn-output fixture for returning spies.

## Activation order

1. Drop source entries expiring on or before the current turn. Gain Sources appends an entry using the operation's base turns times the duration multiplier, scaled once at game speed. Lookups compare both owner and city ID.
2. Each record queries the destination, even if its return turn is −1. That sentinel stays off-map unconditionally. A missing city or changed recorded owner sends a dated spy straight to the capital, regardless of the date. If there is no capital the record disappears. If there is a capital, a mission-aborted notification follows the creation attempt even on failure. When the city is valid, only future returns remain queued. Callback additions remain in the live list and wait for another pass.
3. Send requests for an escape route and then a dragnet priority, even for an empty roster. A request alone does not create an end-turn blocker.

The owner test at `0x2af1c69` deserves care. A saved owner of −1 accepts any existing city. Otherwise XP2 compares the saved owner with the city's current owner, then obtains **the saved owner's** diplomacy to ask about that same current owner. With stable city data, [IsAllied](../src/GameCore/Unit/Movement.cpp) at `0x2983170` always returns false for this pair. Even an alliance between the spy owner and the destination owner does not by itself abort the mission here.

## Return and promotion state

`MoveSpyOffMap` stores the resolved type hash, name index, experience, ordered promotions, return data, controller and old ID before requesting removal. The citizen name stays an index into the owner's name table. A successful return restores the name, redirects all pending promotion choices from the old ID unless it is unsigned −1, sets level and experience, grants saved promotions in order, restores a still-live controller, then signals creation with no city and reports the spy transfer. Granting bypasses random-choice eligibility but still checks promotion class, duplicates and prerequisites.

The next threshold is three times the configured multiplier times the triangular number of the current level. Experience stops there, sets the readiness flags and requests choices only for random-choice units without proposals. For limited choices, XP2 draws from the gameplay stream once per eligible entry, including the last. The delegate resolves to `GetRandNum` at `0x1fe5240`. The shuffle uses erase in order, followed by ascending signed selection counts. Larger pools first use a median-of-three partition that can reorder ties. The depth-limit fallback uses a heap and prefers the right child on ties. The heap fallback is based on static analysis alone. Unlimited choices keep all matching entries in selection order with no draw.

The code reuses the starting unit's ordered set for promotion membership and the combat record for death and barbarian status. Localization, floating experience text and UI are excluded. [Spy operations](spy_operations.md) use this state for sources, history, counterspy rewards, notifications and captured spies. Capture also adds an entry to the defender’s [captivity list](elimination.md).

## Initialization and signals

A living player checks the new city owner for self or an alliance. Each deployed spy on a tile belonging to this city with an active operation clears its operation queue before aborting. The pinned vtable relocation at `0x3aff8f0` identifies the queue call at `0x2af181d` as `Manager::Clear`. The operation manager lookup comes from `World::manager`. Player destruction drops prisoners of that player. The offensive mission handlers deliver the other ten signals internally.
