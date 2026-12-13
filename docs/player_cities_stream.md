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
An existing external building production view retains its definition
table and callbacks. Its Great Work storage, when present, is the same
destination used by the writer and the tourism view. Otherwise the city
transfer state supplies the slots. An external district production view
keeps its callbacks and receives the saved extra count, center and resolved
district list. Supply compatible city, player and map bindings and keep
them alive until teardown. A foreign binding is rejected. Errors during
reuse can leave earlier changes visible.

New nodes use the [city constructor](city_state.md#startup-callbacks-and-removal)
before reading the body. Restoring an occupied slot keeps its subscriptions
and changes the Great Person tile bonus in place. Discarded staged nodes
disconnect their signal handles even on a malformed free list.

A capacity change, roster clear or single slot removal runs `ReleaseCity`
at `0x2893ac0` while the city and owner services are still live. The city
disconnects instance signals, uninitializes resources, events and religion,
and drops its modifier. Bind `check_no_city_references` for the optional
effects validation and `destroy_city_build_ai` for the owner's component
release, including a null component. Archive variables unregister in reverse
order, starting with power and then the separate identity archive.
The queue releases its gameplay state after its
own field unregisters and before trade unregisters. The archive detaches
after the last base field. Ordinary C++ destruction frees the storage.
The two host callbacks supply validation and component disposal.
Synthetic tests check the call order and unchanged gameplay and map RNG.

## Citizen lifetime

The [citizen component](functions/city_components.tsv) has two initialization
steps in a fresh roster slot. In the pinned Linux XP2 disassembly the city
constructor calls the citizen archive wrapper at `0x2892a16`. Its constructor
at `0x289ac90` creates the value at `0x286e990`, which calls
`Initialize(nullptr)`. All 37 ordinary and forced worker counts start at
zero, including the center. Both focus flags start clear for each yield.
At `0x2892ec4` the city calls `Initialize(this)`. Each initialization clears
worker counts, assigned and unassigned totals and the pending appeal flag.
Resizing the focus lists preserves their existing prefix.

The local `Construct` method keeps aggregate worker fixtures usable. The
roster supplies the yield count. Each plot row holds the two worker counts
and each yield row holds the two flags. On removal the C++ destructor
releases focus storage before plot storage. The borrowed parent has no
cleanup. Transfers construct a new city and use the recipient's focus when
the worker provider supplies no yield rows.

`ResetVariable` at `0x28b14e0` is the citizen archive field reset. The
Linux host's `FAutoArchive::reset` calls the virtual slot at offset
`0x50`. The XP2 relocation at `0x3ac0698` resolves that slot. Assignment
copies a fresh temporary, clearing even the focus prefix and leaving
the parent null. Call `Initialize` to attach a city again. General archive
traversal and registration remain external.

An occupied `AddAt` returns the existing city. The
[city reader](functions/city_stream.tsv) dispatches through `0x289a380`
and `0x28b0ce0` to the citizen reader at `0x286e890`. The parent survives
and a short worker array leaves the destination suffix unchanged. A
discarded delta at `0x28b0d00` uses a temporary. The version 2 child and
385-byte stock layout agree with `c6-re/evidence/linux/city-wire.json`.
Direct tests cover self-assignment, independent copies, empty definitions,
a vacant removal, a truncated load and unchanged gameplay and map RNG states.

## Evidence

```sh
target/cpp/check_player_cities_stream /home/phulin/c6-re/artifacts
```

The citizen order replay uses the supplied
`c6-re/artifacts/native-small-citizen-assignment-1/action` captures.
On a fresh load and after rereading the same slot, the command targets
(19, 12) in city 65536. The ordinary worker at index 3 moves to a forced
slot at index 1. The assigned count drops from one to zero. The resulting
18,750 bytes at player offset 723 and the 18-byte gameplay RNG match the
recorded result both times. The RNG stays at seed 3017048674 with 601
draws. This test supplies synthetic plot and surplus queries and invokes
the command directly after preview. It excludes the rest of the player
stream and the turn scheduler.

The optional roster check matched all bytes of 26 archived player-zero city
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
26-case comparison covers the city component and formations. It excludes
the surrounding player, native RNG or post-load gameplay. No original
engine ran.
