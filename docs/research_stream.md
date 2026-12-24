# Saved research and culture

The module symbol table also identifies
the civic index conversion at 0x20173b0 and old tree reader at 0x2ba09c0,
both absent from the initial worklist.

## Player records

XP2 calls the
culture writer at `0x2b4f074` and the technology writer at `0x2b4f0d3`.
The reader calls their counterparts at `0x2b4faac` and `0x2b4fb3b`.

During restoration before roster
attachment the accessors look up existing grants by player ID. The culture record
also restores the policy state from that same turn context or grant record.
Mismatched graphs or policy contexts are rejected before processing the
player prefix.

## Loading order

1. Culture v6 writes civic nodes, iteration order and Great Works.
   The reader clears civics first, reads Great Works even before v5 and
   validates the graph last. Older civic nodes default to −256 Q8 cost.
2. Definition order can change between
   writing and reading. The reader discards unresolved array values,
   keeps the last duplicate and retains queue positions as −1 for missing
   keys. Slot arrays have separate destination and wire counts.
3. The next research or culture change uses the restored queue, progress,
   boosts and overflow. Loading emits no acquisition signals and draws no
   random numbers.
   The player culture reset retains its game signal connection.

The reader consumes the discarded tree record through player technology
v4 and player culture v30. Player culture v25 includes a discarded
government array. Versions 36 through 38 read Great Work object modifiers
and then rebuild them with zero adjustments. Current tourism distribution
clears the per-player visitor list and stores at most one anonymous count.
The stream also preserves additional counts until that redistribution.

## Evidence

The technology slices start at 0x670d and the culture slices at 0x29c0.
For each batch, the two independent starting points are `before` and
`completion-before`. The loaded technology player runs research with
its stored rate and no other science sources. The loaded civic player
receives a direct 2,560 Q8 progress change. Both results match the
complete component bytes at `progress-after` and `after` respectively.

The archived game culture has no
Great Works. Negative slot
sizes, missing required storage, short reads and incompatible array
sizes raise local errors. Loading mutates fields in order without rollback.
The stream routines omit synchronization tracking and the save envelope.
