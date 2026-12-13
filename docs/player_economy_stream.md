# Player Treasury and Resources records

The [stream functions](functions/player_economy_stream.tsv) follow the Linux XP2
operators and constructor field names in the pinned binary. The supplied
`c6-re/evidence/linux/player-treasury.json` and `player-resources.json`
identify the versions and helper addresses.

Bind either or both components on `PlayerRecords` for the version 47 player
body. A missing binding leaves that component with the host callback.

* `treasury_stream` takes the player's live Treasury and improvement hashes in
  collection order. Reads update balances, income caches and discounts silently.
  Before version 4 dispersal defaults to zero. Later records update only the
  listed improvements. Before version 6 the existing deal list survives
  through the self-assignment check at `0x2b9ce1b`.
  Otherwise the saved keys replace it in order, including duplicates. The caller
  supplies the deal lookup when calculating income or maintenance.
* `resources_stream` takes the player's initialized stockpile and the plot yield
  definitions in stockpile order. Initialize with the same visibility view as
  the [reveal manager](resource_reveal.md). Reads reset stock and visibility
  after consuming the version. Before version 7 existing luxury allocations
  survive the self-assignment check at `0x27e845b`. The loop at `0x2b6b5c1`
  clears negative reservations before reading the later lists.
  The unit demand list at component offset `+0x178` is separate from the live
  unit demand query at `0x2b6d5a0`, which reads the unit manager.

The readers accept unknown array keys and consume their values. For known
resources the simulator requires three ownership amounts, matching the owned,
imported and exported slots in `ResourceStock`. Native storage uses a vector.
Reads are incremental and can leave state partially updated after a short
record. Archive synchronization remains external.

## Verification

Direct synthetic tests exercise the version gates, partial arrays, reordering,
truncated inputs, player bindings, post-load extraction and unchanged gameplay
RNG state. To run the separate offline comparisons use

```sh
target/cpp/check_player_economy_stream /home/phulin/c6-re/artifacts
```

The test uses the first Granary snapshot's definition order. All 48 current
components matched byte for byte (152,120 bytes). They cover players 0, 1, 62
and 63 before and after Granary, Iron Mine and Plantation. The test also
reads the older standalone components in
`saves/xp2-gamecore-stream.bin` at offsets 4,952,640 and 4,961,623. The
expected conversion to current versions inserts four zero resource lists
and two zero Treasury fields, restores 49 ordered deal keys and clamps three
negative reservations. These checks use archived bytes in isolation. They do
not exercise native execution or full player restoration.
