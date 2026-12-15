# History persistence and ranking

The [function records](functions/history_stream.tsv) cover the [history manager](history.md), moment values, queries and wire format. The supplied Linux research in `verify-stock-village-era-manager.txt` and `verify-stock-village-era-copy-moment.txt` identifies recording and copy behavior. The pinned XP2 library supplies the stream operators, version gates, ranking filters and component methods. The manager and moment version words are at RVAs `0x2f4a8b0` and `0x2f4af24`.

## Integration

The XP2 game registry registers `HistoryManager` at index 22 in the stock order. The default factory uses the earlier era slot and the game’s default variant keys. Supply `state.history_cities` and `state.history_relations` before creating History. The diplomatic relations factory can attach its query view before slot 22 runs. Keep these dependencies alive until component destruction. Provide moment definitions and the ordered era collection before loading. Standalone managers still accept `Initialize(keys)`.

[GameStream](game_stream.md) uses the registered manager for the history section in Game v3 and later. Without one, its existing callback still owns that section. A load replaces the recorded list and restores the next ID without emitting events, awarding score or changing subscriptions. Live scores belong to Eras. The local component retains its logical archive ID and omits synchronization services.

The v2 manager writes a count, the ordered moments and the next ID. Earlier versions start the counter at zero even when the list contains entries. A v8 moment records its type, turn, coordinates, player, ID, commemoration flag, era hash, extra data, city name, unit citizen name, other city name and awarded score. The vector preserves duplicate keys. The three strings use byte lengths and the zero-length reader leaves the destination unchanged.

Moments through v3 contain the acting player's era, another player and that player's era. The reader resolves both era hashes and passes present values to `SetExtraData` in this order. Before v8 the reader reconstructs the base score from the definition and omits any current player bonus. Local read errors can leave a partial final row. The reader grows vectors as records arrive.

The top-moment queries first apply the supplied predicate in recording order, including for nonpositive limits. Only defined moments with positive current score qualify. The score includes the actor's current pride bonus. Stable descending order follows the native weighted comparator at `0x29debc0`. Results are independent copies with their originally recorded scores. Rival queries require current contact and exclude the observer.

## Verification

The [stream checks](../tests/GameCore/Game/History/Stream.cpp) cover version gates, missing definitions, raw keys, failed reads and writes, ranking and live state after load. The [game check](../tests/Serialization/GameStream.cpp) runs a synthetic Game v22 save and restore with a registered history component. Other sections use the existing fixture bindings.

Run the optional comparison against the supplied files with the following command.

```sh
target/cpp/check_history_stream \
  /home/phulin/c6-re/artifacts/linux-placement-metadata/native-1/before.bin \
  /home/phulin/c6-re/artifacts/saves/xp2-gamecore-stream.bin \
  /home/phulin/c6-re/artifacts/native-small-pantheon-1/action/after-core.bin
```

| File SHA-256 prefix | Offset | Length | Moments |
|---|---:|---:|---:|
| `ff31f4c543e0` | 71,575,366 | 863,801 | 10,439 |
| `a66736f0423e` | 67,504,314 | 863,801 | 10,439 |
| `8ffbcd5e28d8` | 979,859 | 73 | 1 |

The large records are identical, with SHA-256 prefix `bf1eb7c41605`. They cover 133 types across nine eras and 4,171 moments with names. The small record captures the first pantheon. The comparison matched every byte of each complete manager at the given offset. These offsets came from scanning for the version words and first type, parsing the declared count and checking the next ID and following Eras record. This tests isolated manager records. No full archive load or live engine run was performed. Earlier layouts, rank queries and failure cases have synthetic coverage only.
