# Linux XP2 unit records

The Core unit writer is at `0x2c22d00` and the reader at `0x2c231f0`. Version 28 contains 73 fields after
the version number. The domain comes from the restored definition. Archive delta tracking uses another format.

## Roster

A mismatched
ID or owner raises an exception. A failed read can change the destination,
so use a new slot for each unit. The operation queue reader appends to its
destination.

The incoming owner resolves the
formation by slot. A missing link keeps the serialized ID for the next write.
After loading properties the reader clears the borrowed planner, assigns
the component archive ID, calls the optional registration hook, then resolves
the definition and domain in `InitializePostLoad` at `0x2c12d00`.
If an archaeologist has a home city, `subscribe_home` must restore its callback.

The [Rock Band](culture_operations.md) record between religion and trade
uses version 10. The writer emits both limit flags, eleven counters, yield modifiers,
ordered concert plots, district and improvement levels, then district and
improvement tourism. The five hash arrays include unmodified definitions
with zero values.

Combat version 28 writes 30 words and 11 flags after the version. The
fields belong to the live combat and movement views, including the raid
modifiers on unit health. The captured unit type is a definition hash.
The reader restores both views of permission to fight while embarked.

Unit attributes use the [shared attribute codec](city_stream.md#arrays-and-property-maps)
for separate scalar and array tables. XP2's unit attribute stream operators
at `0x2c2a330` and `0x2c2ac70` dispatch to the variable's save and load
at `0x2c20e30` and `0x2c20dc0`. The writer
overlays live values and emits empty key names.

## Player unit manager

A generation
change rekeys the unit and movement entries without moving either object. When the child ID changes, the callback
receives the rekeyed unit and its previous ID after reset and before reading
the unit type and component bodies. On fresh slots the previous ID is the
slot selector.
Existing operations retain the queue reader's append behavior. Loading is incremental.

The loader leaves
map occupancy to the map stream.

The manager reader requires version 22 and its container requires version
65537 with 16-bit slots. Both reject unsupported headers before touching
live units. The writer visits live slots in increasing low-word order. It
writes the generation counter, free count, head, tail and the linked free
slots in allocation order. A released slot goes to the front. Reserving a
specific slot preserves the generation counter. Ordinary allocation advances
it by 65,536 with unsigned wraparound. The reader restores these links before
loading the production and promotion arrays. It calls `SetCanEverTrain` after
fuel demand, then removes units whose definition is missing. Restoring the live combat view
also updates its cached formation strength after reading the player's modifiers.

The [manager records](functions/player_unit_stream.tsv) include the
container and explicit teardown functions. Native evidence comes from the
pinned XP2 disassembly and the field inventory in
`c6-re/docs/linux-player-units.md`.
The reader assumes unique district-grant map keys. The writer uses sorted
keys. Native hash-map iteration order for nonempty district grants is open.
The reader rejects a negative signed free-pass count. The local validation
rules are stricter than the native reader's assumptions about well-formed
records.

## Evidence

Static evidence comes from the pinned Linux XP2 reader and component readers,
plus `c6-re/evidence/linux/unit-archive-schema.json`,
`unit-wire-contracts.json`, `unit-wire-contracts-scalars.json` and
`unit-wire-contracts-variants.json`.
