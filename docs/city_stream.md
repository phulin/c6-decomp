# City save records

The [city stream functions](functions/city_stream.tsv) follow the Linux XP2
writer at `0x2890f30` and reader at `0x28913c0`. Disassembly of build
15296837 establishes the call sequence, field widths and version checks.
Its debug types identify the members. The writer emits version 51.

## Bindings and order

`CityStream::State` borrows a stable `GameCore::City::Instance`, its transfer
state and its Great Work slots. Bind the saved owner's religion and live
`CityYields` before loading. Supply definition hashes in the current
collection order, including loyalty levels. The caller owns map rules,
plot and district rosters, player bindings, activation inputs and RNG.
[City culture](tourism.md#culture-lifetime) holds both plot counters,
the expended-person tile bonus, citizens per Great Work and both ordered
modifier lists. The stream reads these into the existing component and
keeps its parent binding. The city fresh-water flag lives in
`GameCore::City::Growth`, independently of the player housing bonus.

The header covers ownership and transfer, population, the 64 warmonger
penalties, production and yield modifiers, terrain state and the city
name. The untyped attribute map precedes the children. The children run
in this order.

1. Districts, citizens, culture and gold
2. Growth, religion and resources
3. The [production queue](production.md), buildings and city combat state
4. Trade, cultural identity and power

The typed property map precedes the controller ID, founding turn, allowed
improvements, population changes on creation and powered yields. Only
after these fields does the reader update the archive ID and replace
the yield cache with empty entries. A short input throws and leaves
earlier changes visible. The reader keeps the destination manager and
callback bindings in place. It neither inserts the record into the
player roster nor runs post-load subscribers.

## Checks

The test exercises all 51 outer versions synthetically with current
child versions. Separate tests check legacy child fields, row types,
hash remapping, truncation, callback order and two activations with
and without reloads. The synthetic border query consumes one gameplay
draw per turn and ends at the same seed both ways.

The optional offline checks read the supplied archives directly.

```sh
target/cpp/check_city_stream /home/phulin/c6-re/artifacts
python3 -B tests/city_stream.py /home/phulin/c6-re
```

All 16 player-zero city bodies round-tripped byte for byte. They cover Granary,
Settler, Builder, Scout, Warrior, Monument and Campus orders in the
same captures used by the queue comparison, plus the second Granary
turn. The test uses capture-specific offsets and derives catalog order
from the first Granary player's hash arrays. Only the full loyalty
level occurs in these saves. The other three loyalty hashes are test
placeholders.

The Granary replay starts with the 18,669-byte city at offset 747 of
`linux-granary-growth/native-1/action/before-player-0-0.bin`. The test
runs `GameCore::City::TurnManager::DoTurnActivate`, saves the simulated result,
reloads it into another city, updates the religion forecast, admits
the external Monument order and runs a second activation. The outputs
matched all 18,633 and 18,669 bytes at offset 691 of the respective
`granary-round-1/after` and `after` player components. Food went from
3839 to 767 to 1535 Q8. Population rose from one to two. Granary
completion left 1023 Q8 overflow for the Monument.

This test supplies resolved production and culture yields, costs,
building definitions, owner context, a synthetic worker plot set and
a single eligible border plot. The Monument front is accepted externally.
The city calculates growth from the workers and buildings. These checks
cover the city record only. No original engine ran and the archived RNG,
surrounding player component and world scheduler were outside the comparison.

The query-only archive in `native-dynamic-adjacency-1/action` contains
another city at offset 747 in both player-one files. Its 19,065 bytes
include six dynamic bonus rows at offset 1784, with 433 bytes in total.
The test compares the rows independently and the full city before and
after the query. It supplies a completed City Center next to the Campus
at (28, 17) and no static bonuses. The Science values in
`dynamic-adjacency.json` are one for both district queries and zero
without the city. The initial and final 18-byte gameplay RNG records
are identical, with 601 draws. The two city captures are also identical.

The checkpoint 203 test uses the owner trace boundaries from the two
captures identified in `c6-re/evidence/linux/city-wire.json`. Each
capture has 245 building components totaling 657,535 bytes and 178
dynamic adjacency rows totaling 12,379 bytes. All of those records
round-trip byte for byte. Each building name list is empty. The test
uses the first building location array for definition order, the six
stock yield hashes and synthetic ordinals for other scalar references.
This compares selected records from a save and reload of the same game.
It does not compare whole checkpoint cities or their RNG.

## Counted strings and building overrides

The city name and each dynamic bonus description use an unsigned byte
count. Reading a zero count leaves the destination alone. The city name
wrapper at `0x28aba30` passes the existing field to `0x1ff4d20`.
Descriptions never participate in bonus matching.

Building names follow the feature adjustment list in Buildings v10.
Each row carries its own version, a building hash and a saved text key
with arguments. The reader keeps duplicate rows and names for missing
definitions. The replacement hook can query the first stored key after
load. Changing a key replaces the last matching row's text.

The current format in `c6-re/docs/linux-map-state.md` agrees with the
XP2 argument tables at `0x2f88e6c` and `0x2f88e84`. The stream retains
empty argument slots, signed 32-bit integers, 64-bit Linux longs, raw
float and double bits, nested text and argument names. Tests cover
this framing synthetically. The simulator never renders the text.

## Arrays and property maps

The two worker arrays have independent 32-bit counts. Each read fills up
to the initialized plot count, preserves the remaining workers on short
arrays and consumes the excess bytes on long arrays. Tests also check
truncated input and the values that follow the arrays.

The Linux host writes untyped attributes in two tables, each in unsigned
key order. The scalar and array tables may contain the same key. An
array variant uses the low 24 bits of its flags as the element count.
The [shared property adapter](player_property_stream.md) handles raw
buffers, inline values and nested typed maps. The untyped array table
omits the type and modifier prefix and requests bare hashes for nested
maps. City properties request names. Bind `CityStream::property_names`
to supply the host key lookup and registration. Missing names have zero
length. The optional map callbacks receive the record so they can access
both attribute tables.

The supplied `c6-re/docs/linux-unit-wire-variants.md` describes the host
functions at `0x3967ec0` and `0x3968470` for attributes, `0x395ef70`
and `0x395eff0` for typed values, `0x3967da0` and `0x3968060` for array
variants, and `0x3961e50`, `0x3971510`, `0x3971580` and `0x3971330` for
typed maps. These host adapters are excluded from XP2 address counts.

## Limits

The host adapter requires callbacks for other child containers and
unsupported property types. It limits raw buffers to 16 MiB. Text and
property nesting are limited to depth 64. Only current XP2 text records
with one name per named argument are supported. Missing definitions,
nonempty property tables and named buildings have synthetic coverage only.

Bind the district manager for extra district counts. The resource reader
recognizes a staged city by its own ID. Other parent IDs resolve through the
district manager's world. XP2 uses the owner and low 16-bit slot, so
a stale serial resolves to the current occupant. An empty slot leaves
the parent unbound while the destination retains its resource values.
The CLI retains its separate snapshot format.
