# Player Treasury and Resources records

The [stream functions](functions/player_economy_stream.tsv) follow the Linux XP2
operators and constructor field names in the pinned binary.

* `treasury_stream` takes the player's live Treasury and improvement hashes in
  collection order. Reads update balances, income caches and discounts silently.
  Before version 4 dispersal defaults to zero. Later records update only the
  listed improvements. Before version 6 the existing deal list survives
  through the self-assignment check at `0x2b9ce1b`.
  Otherwise the saved keys replace it in order, including duplicates.
* `resources_stream` takes the player's initialized stockpile and the plot yield
  definitions in stockpile order. Reads reset stock and visibility
  after consuming the version. Before version 7 existing luxury allocations
  survive the self-assignment check at `0x27e845b`. The loop at `0x2b6b5c1`
  clears negative reservations before reading the later lists.
  The unit demand list at component offset `+0x178` is separate from the live
  unit demand query at `0x2b6d5a0`, which reads the unit manager.

The readers accept unknown array keys and consume their values. Native storage uses a vector.
Reads are incremental and can leave state partially updated after a short
record.
