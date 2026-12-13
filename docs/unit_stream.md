# Linux XP2 unit records

`initialization::UnitStream` models the individual Core unit writer at
`0x2c22d00` and reader at `0x2c231f0`. Version 28 contains 73 fields after
the version number. The domain comes from the restored definition. The final
field is the host property map. Archive delta tracking uses another format.

## Binding the roster

Create a matching slot with `GrantPlayer::CreateAt` and load formations first.
Pass the same player's movement entry and roster unit to `Read`. A mismatched
ID or owner raises an exception. A failed read can change the destination,
so use a new slot for each unit. The operation queue reader appends to its
destination. Supply the exact operation definitions, registered handlers,
unit definitions and collection-order hashes. Bind `StartingGrants::experience`
and the writer's const experience lookup to the same store.

The version read precedes `ResetUnit`. The incoming owner resolves the
formation by slot. A missing link keeps the serialized ID for the next write.
After loading properties the reader clears the borrowed planner, assigns
the component archive ID, calls the optional registration hook, then resolves
the definition and domain in `InitializePostLoad` at `0x2c12d00`. It refreshes
the simulator's movement, health and trade views without running placement,
promotion or turn events. Bind `maintenance` for a live activation record.
If an archaeologist has a home city, `subscribe_home` must restore its callback.

Five nested calls use ordered stream bindings. Supply the combat modifiers,
rock band, espionage, attributes and final properties in both directions.
For properties, `WriteScalarProperties` and `ReadScalarProperties` support
inline 32-bit integer values with empty key names. The writer assumes an
attached property manager. Supply a host implementation for named keys,
nested maps, arrays and other types. The archive registration hook can
observe the ID change. Host dirty-wrapper history, the enclosing player
units collection, map membership, and native iteration order after changes
to promotion class tables remain outside this implementation.

## Evidence and checks

Static evidence comes from the pinned Linux XP2 reader and component readers,
plus `c6-re/evidence/linux/unit-archive-schema.json`,
`unit-wire-contracts.json`, `unit-wire-contracts-scalars.json` and
`unit-wire-contracts-variants.json`. The [function records](functions/unit_stream.tsv)
map 29 distinct addresses to direct tests. Synthetic tests cover current
round trips, selected older versions including 1, 19 and 27, mismatched
slots, truncation, operation parameters, reset and registration order,
and unchanged gameplay and map RNG counters.

`tests/unit_stream.py` visits the before and after unit records listed in
six archived Linux action directories for Granary growth, Farm construction,
the last Builder charge, Move To, the movement turn and Iron Mine stockpile.
It uses each manifest's unit ID, definition index, domain and formation ID,
and derives definition hash order from the dense arrays. The comparison
checks 65 units and six queued nodes. All **217,157 of 311,732 bytes** in the
supported regions matched on reserialization. The test binds the scalar
property adapter and checks the movement property in seven records. It
checks offsets and excludes the other four external component bodies in
both directions. Every captured result comes from an existing archive.
These results establish neither independent rules loading nor full save
or turn parity.

```sh
cmake --build target/cpp --target check_unit_stream
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored all -E 'test(=unit_stream) | test(=captured_unit_stream)'
```
