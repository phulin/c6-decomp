# City save records

The [city stream functions](functions/city_stream.tsv) follow the Linux XP2
writer at `0x2890f30` and reader at `0x28913c0`. Disassembly of build
15296837 establishes the call sequence, field widths and version checks.
Its debug types identify the members. The writer emits version 51.

## Bindings and order

`CityStream::State` borrows a stable `found_city::Record`, its transfer
state and its Great Work slots. Bind the saved owner's religion and live
`CityYields` before loading. Supply definition hashes in the current
collection order, including loyalty levels. The caller owns map rules,
plot and district rosters, player bindings, activation inputs and RNG.
The record holds the expended-person tile bonus. Use the same state across
reads and writes to retain the separate plots-from-culture counter and
city fresh water flag. The latter is independent of the
player's housing bonus.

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

The optional offline check reads the supplied archives directly.

```sh
target/cpp/check_city_stream /home/phulin/c6-re/artifacts
```

All 16 city bodies round-tripped byte for byte. They cover Granary,
Settler, Builder, Scout, Warrior, Monument and Campus orders in the
same captures used by the queue comparison, plus the second Granary
turn. The test uses capture-specific offsets and derives catalog order
from the first Granary player's hash arrays. Only the full loyalty
level occurs in these saves. The other three loyalty hashes are test
placeholders.

The Granary replay starts with the 18,669-byte city at offset 747 of
`linux-granary-growth/native-1/action/before-player-0-0.bin`. The test
runs `CityTurnManager::DoTurnActivate`, saves the simulated result,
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

## Arrays and property maps

The two worker arrays have independent 32-bit counts. Each read fills up
to the initialized plot count, preserves the remaining workers on short
arrays and consumes the excess bytes on long arrays. Tests also check
truncated input and the values that follow the arrays.

The Linux host writes untyped attributes in two tables. The built-in
adapter reads and writes the scalar table as 32-bit key and value pairs,
and requires an empty array table. The typed property adapter supports
inline scalar values, [selected arrays](player_property_stream.md) and
nested maps. City saves request names and emit
empty key names without a host name registry. Plots use bare hashes.
The reader retains hashes and skips the optional names. The city and plot
checks cover these encodings with synthetic data.

The host functions are outside the XP2 module. The relevant executable
addresses are `0x3967ec0` and `0x3968470` for untyped tables, and
`0x3961e50`, `0x3971510`, `0x3971580` and `0x3971330` for typed maps.
These adapters are excluded from XP2 address counts.

## Limits

Supply callbacks for attribute arrays and other unsupported values.
A nonempty localized building override is rejected. Adjacency descriptions
are consumed and written back empty. Bind the tourism view for its
modifiers and the district manager for extra district counts. The
resource reader requires the matching city ID. Legacy child records,
missing definitions, nonempty maps and unusual modifiers have no
archived equivalence claim. The CLI retains its separate snapshot format.
