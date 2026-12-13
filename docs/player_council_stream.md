# Congress and Influence player records

Bind `PlayerRecords::congress_stream` and `PlayerRecords::influence_stream`
independently. An absent binding delegates that component to the player stream
callback. With both bound, use the same `EnvoyPlayer`. Supply dense, unique
definition hashes in collection order for minor bonuses, resolutions and
yields. The caller retains ownership of these collections and the live records.

Congress v12 precedes Cities. Its save includes the Great Person favor
modifier held in `PlayerRecords::bonuses`, the envoy and trade route favor
tables and the last reported diplomatic victory points. The load preserves
the current victory point total and the two unsaved turn markers. Minor bonus
tables resize and overlay previous values. A missing new value throws because
the native resize leaves it uninitialized. Government slot amounts use
positions. A refund has its own version word and resolution hash.

Influence v22 follows Great People points. Loading calls
`EnvoyPlayer::Initialize` with the saved slot. An existing binding skips the
reset. The considered flag survives either path. Before v3, points and base
income convert from whole units to Q8. Before v8, suzerain presence supplies
the sight count. Before v14, maximum receipts copy the received counts.
The simulation requires 64 entries in each per-player vector and permits a
variable number of levy discounts. An embedded record must agree with its
player ID. These checks and short reads can throw after earlier fields have
changed. Native archive dirty tracking is outside the model.

## Evidence

The [function records](functions/player_council_stream.tsv) follow the pinned
Linux XP2 disassembly and the supplied `c6-re/docs/linux-player-components.md`,
`linux-player-indexed-int-review.md` and `linux-player-influence.md`. Tests
exercise every version gate through Congress 12 and Influence 22, including
nested refunds, failed reads, existing state, signal suppression, player
dispatch and unchanged gameplay and map RNG counters.

Run the optional comparison with the local captures.

```sh
target/cpp/check_player_council_stream /home/phulin/c6-re/artifacts
```

The first save from each of `linux-save-normalization/trace-captured-1` and
`trace-benchmark-1` supplies 43 paired owner ranges. Both share one setup.
The test takes the first player's minor bonus and yield hash sequences as
catalogs. All 86 Congress and 86 Influence records matched byte for byte
(207,260 bytes). All captured refund lists were empty. The separate legacy checks use player zero in
`saves/xp2-gamecore-stream.bin` and inspect Congress v6 at
[4,670,580, 4,670,773) and Influence v18 at [5,122,290, 5,124,143).
They check selected values and end positions. No engine execution, native
load comparison or complete save restoration is claimed.
