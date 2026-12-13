# Player city saves

The [function records](functions/player_cities_stream.tsv) follow the Linux XP2
operators at `0x2a579d0` and `0x2a57ac0` in build 15296837. The writer emits
version 15. The game stores each [city body](city_stream.md) in a recycled
ID container. A slot index precedes each body, which carries the full ID.
The container ends with the generation in the upper 16 bits, the number of
free slots, the head and tail, and the free slots in allocation order.

The remaining player data includes fresh-water housing, urban defenses,
the home continent and continent list, peak city count, two population
modifiers, four production ban lists and ordered building replacements.
The reader accepts the historical count-only and two tagged container
formats. Before version 9 it derives the peak from the live count or the
older founding flag. Version 14 upgrades a list of buildings using the
first resolved replacement row. Version 15 stores pairs. Loading rebuilds
the construction table without applying replacement events.

## Integration

Set `PlayerRecords::cities` to a `PlayerCitiesStream` to handle the city
component between Congress and diplomacy. An absent binding keeps the
host callback. Bind the live roster, the owner's district and building
production managers, the same map and plot yield rules, continent hashes,
and the live `BuildingOverrides` with the player definitions and traits.
Supply tourism rules to calculate live tourism and Great Work yields.
Stored modifiers also round-trip without these rules. Supply Great Work
culture and slot definitions to replace existing buildings after loading.

The load reconstructs the live order, capital, queues, local building
completion destinations, Great Work slots, transfer records, religion
and identity views. The district manager must still resolve saved
district IDs. The host supplies any additional placement, resource,
completion or event bindings and invokes post-load initialization.
The child city codec's restrictions still apply.

The [roster reload rules](initialization.md#reloading-a-populated-roster)
also apply to cities. Newly allocated rosters stage city and transfer
nodes until the free chain is valid. Reused cities retain their addresses,
owned production bindings and transfer nodes through generation changes.
The loader rejects an externally bound production view that it would
otherwise replace. Errors during reuse can leave earlier changes visible.

New nodes use the [city constructor](city_state.md#startup-callbacks-and-removal)
before reading the body. Restoring an occupied slot keeps its subscriptions
and changes the Great Person tile bonus in place. Discarded staged nodes
disconnect their signal handles even on a malformed free list.

A capacity change, roster clear or single slot removal runs `ReleaseCity`
at `0x2893ac0` while the city and owner services are still live. The city
disconnects instance signals, uninitializes resources, events and religion,
and drops its modifier. Bind `check_no_city_references` for the optional
effects validation and `destroy_city_build_ai` for the owner's component
release, including a null component. The build queue is released next.
Ordinary C++ destruction frees the record's storage. Native archive
wrappers and the internals of the two host callbacks remain external.
Synthetic tests check the call order and unchanged gameplay and map RNG.

## Evidence

```sh
target/cpp/check_player_cities_stream /home/phulin/c6-re/artifacts
```

The optional check matched all bytes of 26 archived player-zero city
components and their formation components, both on the first read and
after a second read into the same rosters. The formation reader starts
after the 98-byte version 47 prefix. The city slices use capture-specific offsets and definition
order inferred from the Granary save. They include the 16 city captures
used by the city body test, an empty roster, first and second settlements,
and cities before and after keeping or razing a settlement. The post-raze
record retains generation two and peak two with one live city. The three
Granary components measured 18,786, 18,750 and 18,786 bytes.

The next allocation after each load, versions 1 through 15, malformed
input handling, the player stream callback order, building changes and
unchanged gameplay and map RNG counters have synthetic checks. The
archive comparison covers the city component only. It does not compare
the surrounding player, native RNG or post-load gameplay. No original
engine ran.
