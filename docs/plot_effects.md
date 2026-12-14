# Linux XP2 plot effects

The [51 function records](functions/plot_effects.tsv) cover thirteen effects and the city and player methods that update their state. The [implementation](../src/GameEffects/Effects/Plot.cpp) uses the same records as [plot yields](plot_yield.md). The caller supplies the resolved argument values, selects the effect and invokes it on the live city, player or plot subject. These operations draw no random numbers.

## Improvement properties

The caller binds a plot interface as a location callback and supplies the current rules object. Missing interfaces, missing maps and invalid locations fail before allocating properties. For valid plot coordinates, the native improvement handle is valid even on a tile with no improvement type. An absent improvement map is created on first edit. A preexisting incompatible container or unmappable coordinate is treated as a failed operation here. Native callers expect valid writable objects.

`AdjustImprovementProperty` hashes the Key string and converts Amount from signed Q8 by arithmetic shift. Applying adds to the current scalar, and removing subtracts. Both write the low 32 bits as an integer, including zero. A missing or nonnumeric old value contributes zero. This lets an effect change a direction mask through the same property map read by the improvement handle.

`GrantImprovementAdjacentYields` uses ScalingFactor, defaulting to 100. The apply path at `0x23ae2a0` creates a fresh map and visits each on-map neighbor in direction order. For each definition it queries that neighbor's ordinary plot yield for the local observer, multiplies by the factor in signed 64 bits, divides by 100 toward zero and accumulates the result by yield hash in 32 bits. A duplicate hash accumulates again. The old grant stays visible throughout the scan. Only the completed map replaces property `0x877b95f0`. Later changes to a neighbor take effect on reapplication. Removal at `0x23ae500` clears an existing value and leaves the key in place. Supply a map factory for alternate creation outcomes. The default creates a standard empty typed map.

## City and player changes

| Effect | Application and removal |
| --- | --- |
| City yield per flood | Use opposite signed deltas. Initialize the city's list to the number of yields. Invalid indices share a mutable fallback. |
| Terrain yield from adjacent improvements | Append positive amounts for a present improvement. Remove keeps only the prefix before the first equal terrain, improvement or amount. It ignores yield. |
| City yield per terrain class for an improvement | Append when both references are present. Remove passes the negated amount and stops copying on equality of yield, improvement or amount. |
| Player yield per Great Person class on a resource | Both operations pass the original signed amount. Nonnegative changes append when all three references are present. Negative changes keep only the prefix before the first exact match, including the negated amount. |
| Valid improvement terrain | Append a valid pair. Membership requires both fields. Removal stops copying on equality of either field. |
| City improvement permission | Append even a missing type. Remove only the first equal entry and preserve all subsequent entries. |

The removal loops are visible at `0x2898050`, `0x2898280`, `0x2898410` and `0x2b12fb0`. Each carries a flag that prevents later insertions. The distinct permission loop at `0x2898f20` resumes copying after a match. The Great Person effect reads the original amount at `0x23527d5`. The terrain class effect negates it at `0x23cfa69`.

## District adjacency

The five adjacency effects add rows to the city's [dynamic adjacency list](functions/district_adjacency.tsv). Terrain, feature and improvement effects pass their own selector. District and river effects set separate flags. All five initialize Amount from signed Q8. TilesRequired defaults to one and uses the same conversion, except for the river call at `0x23af1c4` which always passes one. The effects use a minimum appeal of −1. Removal targets the district, yield and selectors, so rows with different amounts or divisors can disappear together. Localized descriptions have no role in this calculation.

## Evidence and limits

The [direct checks](../tests/GameEffects/Effects/Plot.cpp) use synthetic rules and initialized plot state. They verify stored properties, ordering, duplicate keys across yield definitions, signed overflow, removal, and the resulting yields. The source evidence is static disassembly of the pinned Linux XP2 library and matching host identified in [plot yields](plot_yield.md). No engine or native differential run was performed. Modifier scheduling, definition and subject resolution, complete builder eligibility, save import, allocator internals and archive tracking remain outside this module.
