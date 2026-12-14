# Building and district pillage

The [setters](../src/GameCore/District/Pillage.cpp) change the same building and district records used by [city yields](city_yield.md) and [production](production.md). Bind `queue.effects.districts` to the city's district roster. Set `queue.effects.pillage` to a [PillageEffects](../include/GameCore/District/Pillage.hpp) for map validation, bridge lookup, live domain bits, [fallout](fallout.md) and event callbacks.

Both setters use `PILLAGE_BUILDING_REPAIR_PERCENT`. The base parameter is 25 in the supplied Linux `Base/assets/gameplay/data/globalparameters.xml`. The shared override takes precedence over the district binding. Pillage credits 100 minus this percentage. Production multiplies the current whole cost by that number in 32 bits and divides by 100 toward zero before converting to Q8. Repair requests 100 percent. Neither setter draws RNG directly.

## Buildings

At `0x2864ba0`, an unchanged flag returns immediately unless forced. A valid plot allows the flag and progress writes. Only pillage with an actor other than −1 requests an owner notification (`0x0cfc1e1c`). The bridge domain bit 4 changes after notification and before the building signal. A missing plot or unavailable editable map skips the writes, notification and bridge change. The signal still carries the requested flag. XP2 looks up the building location again after the signal and uses that result for both the event (`0xe66012a7`, `0x51330671`) and appeal.

The queue calls the setter after popping a completed building repair, before clearing the construction plot, updating the era and clearing progress. A reactor age reset can request the same repair through the owning city's binding without completing an order. The [tests](../tests/GameCore/District/Pillage.cpp) exercise both callers.

## Districts

The coordinate overload at `0x2885b20` checks that its type resolves to a catalog index. A value outside the catalog must exceed `0x7ff` unsigned to qualify for hash lookup. The search then takes the first instance at the exact coordinates, even if its type differs. This search skips missing roster entries. The completion and pillage queries at `0x2885870` and `0x2885940` use the same type validation and coordinate search. Both return false if the type is invalid or the district is missing. The type lookup at `0x28852f0` stops at the first missing entry and optionally accepts direct replacements in either direction.

The instance overload at `0x2885c00` returns for null. Every other call writes the flag, even on repeats. The queue seeds repair progress only when there is no zoning plot. A repair can move zoning to another pillaged district of the same type. Canal domain bit 1 changes after the queue update. Repair removes fallout before the repaired signal. Pillage sends its signal before requesting an owner notification for a named actor and defined district. Transfer values other than −1 suppress the corresponding gameplay signal. Both paths still report the district and completion percentage (`0x6d7163b0`, `0x51330671`) before updating appeal.

## Evidence and limits

The local Linux research in `c6-re/artifacts/linux-specialist-assignment-timing/{building,district}.asm` covers the two main setters. The pinned XP2 module supplies the [related functions](functions/pillage.tsv), the queue call sites at `0x2858f92` and `0x2859131`, and the reactor reset call at `0x29a9098`. Tests use synthetic inputs and disassembly-derived expectations. No live or recorded native comparison ran for these transitions.

Supply initialized definition tables, resolved city order and valid district locations. The caller supplies the building's whole production cost. With no map binding, the stand-alone building queue treats nonnegative locations as prevalidated. The city owns the callback context for component IDs and notification recipients. Signal subscribers, notification acceptance, reporting and appeal recomputation remain external. Unit pillage legality, plunder and movement costs are separate operations.
