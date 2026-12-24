# City save records

The [city stream functions](functions/city_stream.tsv) follow the Linux XP2
writer at `0x2890f30` and reader at `0x28913c0`. Disassembly of build
15296837 establishes the call sequence, field widths and version checks.
Its debug types identify the members. The writer emits version 51.

## Order

[City culture](tourism.md#culture-lifetime) holds both plot counters,
the expended-person tile bonus, citizens per Great Work and both ordered
modifier lists. The city fresh-water flag lives in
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
earlier changes visible.

## Evidence

All 16 player-zero city bodies round-tripped byte for byte. They cover Granary,
Settler, Builder, Scout, Warrior, Monument and Campus orders in the
same captures used by the queue comparison, plus the second Granary
turn. Only the full loyalty
level occurs in these saves. The other three loyalty hashes are test
placeholders.

The Granary replay starts with the 18,669-byte city at offset 747 of
`linux-granary-growth/native-1/action/before-player-0-0.bin`. The outputs
matched all 18,633 and 18,669 bytes at offset 691 of the respective
`granary-round-1/after` and `after` player components. Food went from
3839 to 767 to 1535 Q8. Population rose from one to two. Granary
completion left 1023 Q8 overflow for the Monument.

The Science values in
`dynamic-adjacency.json` are one for both district queries and zero
without the city. The initial and final 18-byte gameplay RNG records
are identical, with 601 draws. The two city captures are also identical.

Each capture has 245 building components totaling 657,535 bytes and 178
dynamic adjacency rows totaling 12,379 bytes. All of those records
round-trip byte for byte. Each building name list is empty.

## Counted strings and building overrides

The city name and each dynamic bonus description use an unsigned byte
count. Reading a zero count leaves the destination alone. The city name
wrapper at `0x28aba30` passes the existing field to `0x1ff4d20`.
Descriptions never participate in bonus matching.

Building names follow the feature adjustment list in Buildings v10.
Each row carries its own version, a building hash and a saved text key
with arguments. The reader keeps duplicate rows and names for missing
definitions. Changing a key replaces the last matching row's text.

The current format in `c6-re/docs/linux-map-state.md` agrees with the
XP2 argument tables at `0x2f88e6c` and `0x2f88e84`. The stream retains
empty argument slots, signed 32-bit integers, 64-bit Linux longs, raw
float and double bits, nested text and argument names.

## Arrays and property maps

The two worker arrays have independent 32-bit counts. Each read fills up
to the initialized plot count, preserves the remaining workers on short
arrays and consumes the excess bytes on long arrays.

The Linux host writes untyped attributes in two tables, each in unsigned
key order. The scalar and array tables may contain the same key. An
array variant uses the low 24 bits of its flags as the element count. The untyped array table
omits the type and modifier prefix and requests bare hashes for nested
maps. City properties request names. Missing names have zero
length.

The supplied `c6-re/docs/linux-unit-wire-variants.md` describes the host
functions at `0x3967ec0` and `0x3968470` for attributes, `0x395ef70`
and `0x395eff0` for typed values, `0x3967da0` and `0x3968060` for array
variants, and `0x3961e50`, `0x3971510`, `0x3971580` and `0x3971330` for
typed maps. These host adapters are excluded from XP2 address counts.

## Limits

Text and
property nesting are limited to depth 64. Only current XP2 text records
with one name per named argument are supported.

XP2 uses the owner and low 16-bit slot, so
a stale serial resolves to the current occupant.
