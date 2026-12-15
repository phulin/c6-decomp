# Linux XP2 unit records

`Simulation::Initialization::UnitStream` models the individual Core unit writer at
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

The [Rock Band](culture_operations.md) record between religion and trade
uses version 10. Supply yield, district and improvement hashes in definition
order. The writer emits both limit flags, eleven counters, yield modifiers,
ordered concert plots, district and improvement levels, then district and
improvement tourism. The five hash arrays include unmodified definitions
with zero values. The reader restores the unit's own band and leaves its
parent binding intact. Synthetic checks exercise nonzero venue changes,
reordered definitions, skipped hashes and invalid records.

Combat version 28 writes 30 words and 11 flags after the version. The
fields belong to the live combat and movement views, including the raid
modifiers on unit health. The captured unit type is a definition hash.
The reader restores both views of permission to fight while embarked.

Bind `UnitStream::espionage` to the live `GameCore::Unit::Espionage` for
every unit, including non-spies. The parent must match the roster slot.
Use the same operation definitions as `StartingGrants::operation_definitions`.
Supply collection-order district and technology hashes in `UnitStreamTypes`.
Version 7 writes two ordered vectors. Each bonus and time reduction carries
its own version and operation hash. The reader replaces the vectors and
publishes the mission index to the operation queue. The escape district and
stolen technology use definition hashes. The stolen Great Work uses its
signed list index. Rekey and discard any external spy views with experience.

Unit attributes use the [shared attribute codec](city_stream.md#arrays-and-property-maps)
for separate scalar and array tables. XP2's unit attribute stream operators
at `0x2c2a330` and `0x2c2ac70` dispatch to the variable's save and load
at `0x2c20e30` and `0x2c20dc0`. Host signals and unsupported child
containers remain outside the shared codec. The final typed property map
defaults to `WriteScalarProperties` and `ReadScalarProperties`. The writer
overlays live values and emits empty key names. Supply `write_properties`
and `read_properties` for registered names.
The archive registration hook can
observe the ID change. Host dirty-wrapper history, map membership and native iteration order after
changes to promotion class tables remain outside this implementation.

## Player unit manager

Bind `PlayerRecords::unit_stream` to a `PlayerUnitStream` to use the native
Units component between Treasury and Eras. An absent binding leaves that
component with the existing `PlayerPart::units` callback. Share the same
`GrantPlayer`, formations and movement entries with the activation roster.
Supply the player's `UnitManager`, training traits, individual `UnitStream`
and civic, technology and resource hashes in collection order.

The [roster reload rules](initialization.md#reloading-a-populated-roster)
apply to both live views. The reader selects the unit by slot, reads the
child version and calls `ResetUnit` before reading the full ID. A generation
change rekeys the unit and movement entries without moving either object.
Experience can be bound by address. Bind `PlayerUnitStream::rekey` for
host components indexed by full ID. When the child ID changes, the callback
receives the rekeyed unit and its previous ID after reset and before reading
the unit type and component bodies. On fresh slots the previous ID is the
slot selector. Repeated reads of an unchanged key skip this callback.
Existing operations retain the queue reader's append behavior. Loading is incremental. On failure discard the partially loaded
state and any external views.

On a capacity change, bind `discard` to release borrowed external views
while the original units are still available. [Unit teardown](unit_lifetime.md)
clears the modifier, checks references when bound and disconnects the
archaeology subscription. The loader leaves
map occupancy to the map stream. Same-capacity reloads, changed generations,
teardown order and unsafe overlap have synthetic tests.

The manager reader requires version 22 and its container requires version
65537 with 16-bit slots. Both reject unsupported headers before touching
live units. The writer visits live slots in increasing low-word order. It
writes the generation counter, free count, head, tail and the linked free
slots in allocation order. A released slot goes to the front. Reserving a
specific slot preserves the generation counter. Ordinary allocation advances
it by 65,536 with unsigned wraparound. The reader restores these links before
loading the production and promotion arrays. It calls `SetCanEverTrain` after
fuel demand, then removes units whose definition is missing. Bind `discard`
to detach external views before that removal. Restoring the live combat view
also updates its cached formation strength after reading the player's modifiers.

The [manager records](functions/player_unit_stream.tsv) include the
container and explicit teardown functions. Native evidence comes from the
pinned XP2 disassembly and the field inventory in
`c6-re/docs/linux-player-units.md`. Synthetic tests cover the current manager
and container, rejected headers, slot reuse, missing definitions, nested player
dispatch, promotion records and unchanged RNG counters.
The reader assumes unique district-grant map keys. The writer uses sorted
keys. Native hash-map iteration order for nonempty district grants is open.
The reader rejects a negative signed free-pass count. The local validation
rules are stricter than the native reader's assumptions about well-formed
records.

## Evidence and checks

Static evidence comes from the pinned Linux XP2 reader and component readers,
plus `c6-re/evidence/linux/unit-archive-schema.json`,
`unit-wire-contracts.json`, `unit-wire-contracts-scalars.json` and
`unit-wire-contracts-variants.json`. The [function records](functions/unit_stream.tsv)
map 41 distinct addresses to direct tests. Synthetic tests cover current
round trips, selected older versions including 1, 19 and 27, mismatched
slots, truncation, operation parameters, reset and registration order,
and unchanged gameplay and map RNG counters. Direct checks use nonzero
combat and raid modifiers, espionage bonuses, time reductions, mission
and loot fields, and separate scalar and array attributes sharing a key.
They also cover reordered definitions, truncated records and a wrong spy
parent.

`tests/unit_stream.py` visits the before and after unit records listed in
six archived Linux action directories for Granary growth, Farm construction,
the last Builder charge, Move To, the movement turn and Iron Mine stockpile.
It uses each manifest's unit ID, definition index, domain and formation ID,
and derives definition hash order from the dense arrays. The comparison
checks 65 units and six queued nodes. All **311,732 bytes** matched on
reserialization. It checks the movement property in seven records and the
live higher diplomatic visibility combat modifier in all 65. That modifier
is +3 in 44 records and zero in the other 21. The captures have no espionage
bonus or reduction rows and both attribute tables are empty.
The same test locates the unique version 22, container version 65,537 and
16-bit index-width header in each of 48 archived player bodies. It checks
the embedded units against the separate unit files and the next Eras
version at the calculated end. All **621,860 bytes** matched, including
the same 65 units and **310,128 bytes** outside them. A second read of
each of the 48 player components checks the restored fields, serial and
appended queue sizes. The byte totals count
only the first write. This exercises replay locally and provides no
native measurement of loading over occupied slots. The captures contain no district grants or proposed and base
promotions. Civic and technology tables here use the observed unlock hashes.
These checks establish wire agreement with supplied definition identities.
Full game loads and live native turns remain untested by this comparison.

```sh
cmake --build target/cpp --target check_unit_stream
C6_RE_DIR=/home/phulin/c6-re cargo nextest run --locked --run-ignored all -E 'test(=unit_stream) | test(=captured_unit_stream)'
```
