# History persistence and ranking

The [function records](functions/history_stream.tsv) cover the [history manager](history.md), moment values, queries and wire format. The manager and moment version words are at RVAs `0x2f4a8b0` and `0x2f4af24`.

## Gameplay behavior

The XP2 game registry registers `HistoryManager` at index 22 in the stock order. The default factory uses the earlier era slot and the game’s default variant keys. The diplomatic relations factory can attach its query view before slot 22 runs.

A load replaces the recorded list and restores the next ID without emitting events, awarding score or changing subscriptions. Live scores belong to Eras. The local component retains its logical archive ID and omits synchronization services.

The v2 manager writes a count, the ordered moments and the next ID. Earlier versions start the counter at zero even when the list contains entries. A v8 moment records its type, turn, coordinates, player, ID, commemoration flag, era hash, extra data, city name, unit citizen name, other city name and awarded score. The vector preserves duplicate keys. The three strings use byte lengths and the zero-length reader leaves the destination unchanged.

Moments through v3 contain the acting player's era, another player and that player's era. The reader resolves both era hashes and passes present values to `SetExtraData` in this order. Before v8 the reader reconstructs the base score from the definition and omits any current player bonus. Local read errors can leave a partial final row. The reader grows vectors as records arrive.

Only defined moments with positive current score qualify. The score includes the actor's current pride bonus. Stable descending order follows the native weighted comparator at `0x29debc0`. Results are independent copies with their originally recorded scores. Rival queries require current contact and exclude the observer.

## Evidence

| File SHA-256 prefix | Offset | Length | Moments |
|---|---:|---:|---:|
| `ff31f4c543e0` | 71,575,366 | 863,801 | 10,439 |
| `a66736f0423e` | 67,504,314 | 863,801 | 10,439 |
| `8ffbcd5e28d8` | 979,859 | 73 | 1 |

The large records are identical, with SHA-256 prefix `bf1eb7c41605`. They cover 133 types across nine eras and 4,171 moments with names. No full archive load or live engine run was performed.
