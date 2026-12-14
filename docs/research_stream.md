# Saved research and culture

The [technology](../include/Serialization/ResearchStream.hpp) and
[culture](../include/Serialization/CultureStream.hpp) stream functions read or write
one Linux XP2 component body at the current position. They use the live
graphs, player records and policy state. The caller locates the component
within a larger save and supplies the loaded definition collections.
See the [function records](functions/research_stream.tsv) for the pinned
entry points and direct tests. The module symbol table also identifies
the civic index conversion at 0x20173b0 and old tree reader at 0x2ba09c0,
both absent from the initial worklist.

## Player records

Supply `PlayerRecords::culture_catalog` and `tech_rules` independently to
let the version 47 player stream handle those components. XP2 calls the
culture writer at `0x2b4f074` and the technology writer at `0x2b4f0d3`.
The reader calls their counterparts at `0x2b4faac` and `0x2b4fb3b`.
Omitted bindings still use the corresponding component callback.

The player accessors borrow current upkeep state when installed. Otherwise
an attached city roster supplies its owner's grant record directly, even
before the player ID is initialized. During restoration before roster
attachment the accessors look up existing grants by player ID. The culture record
also restores the policy state from that same turn context or grant record.
Mismatched graphs or policy contexts are rejected before processing the
player prefix. The synthetic `player_body` test in `tests/Serialization/ResearchStream.cpp`
checks both directions across this boundary and supplies marker bytes for
unrelated components.

## Loading order

1. Load the [technology graph](research_init.md) and the culture graph.
   Culture v6 writes civic nodes, iteration order and Great Works. Bind
   `GameCore::Game::Culture::works` and supply Great Work hashes for nonempty stores.
   The reader clears civics first, reads Great Works even before v5 and
   validates the graph last. Older civic nodes default to −256 Q8 cost.
   Calling the separate post-load hooks can rebuild an empty graph.
2. Load player technology v6 and player culture v45. Both readers reset
   state after reading the version. Culture takes its live
   `PlayerPolicies` alongside `GameCore::Player::Culture`. Supply policy and
   government hashes in the rules and tier hashes in `CultureCatalog`.
   Supply building, district, improvement and feature hashes for the
   corresponding modifier records. Definition order can change between
   writing and reading. The reader discards unresolved array values,
   keeps the last duplicate and retains queue positions as −1 for missing
   keys. Slot arrays have separate destination and wire counts.
3. The next research or culture change uses the restored queue, progress,
   boosts and overflow. Loading emits no acquisition signals and draws no
   random numbers. Bind the usual player listeners and turn inputs.
   The player culture reset retains its game signal connection.

The reader consumes the discarded tree record through player technology
v4 and player culture v30. Player culture v25 includes a discarded
government array. Versions 36 through 38 read Great Work object modifiers
and then rebuild them with zero adjustments. Current tourism distribution
clears the per-player visitor list and stores at most one anonymous count.
The stream also preserves additional counts until that redistribution.

## Evidence and limits

The archived check uses the verified XP2 rules catalog, the game graphs
and the player zero records from `c6-re/artifacts/linux-research-batch`
(batch 8258) and `linux-civic-batch` (batch 28119). It matches all 1,645
bytes of game culture and 29,852 bytes across eight player records.
The technology slices start at 0x670d and the culture slices at 0x29c0.
For each batch, the two independent starting points are `before` and
`completion-before`. The loaded technology player runs research with
its stored rate and no other science sources. The loaded civic player
receives a direct 2,560 Q8 progress change. Both results match the
complete component bytes at `progress-after` and `after` respectively.

Run the comparison after building `check_research_stream`.

```sh
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored ignored-only -E 'test(=captured_research_stream)'
```

No engine ran for these comparisons. The archived game culture has no
Great Works. Historical versions, nonempty works, most modifiers,
definition changes and continuation with boosts use synthetic inputs.
The model assumes ordinary XP2 streams with 64 tourism entries per
array and empty policy IDs in slot additions and removals. Negative slot
sizes, missing required storage, short reads and incompatible array
sizes raise local errors. Loading mutates fields in order without rollback.
The stream routines omit synchronization tracking and the save envelope.
