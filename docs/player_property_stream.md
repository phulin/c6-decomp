# Player properties and typed values

Bind `PlayerRecords::property_stream` to a `PlayerPropertyStream` for the
same live player. The binding is optional. Without it the caller handles
`PlayerPart::properties`. A mismatched player fails before the first byte.
Both branches of the version 47 player body reach this map immediately
before the goody hut replacement table. There is no extra count or version.

The pinned XP2 writer at `0x2b4ee00` calls the host serializer at
`0x2b4f429` with option 1. At `0x2b5007f` the reader at `0x2b4f490`
edits the archive variable before calling the host reader with no manager
override. The shared adapter calls the supplied name lookup when saving
and registers nonempty names before loading values. Saved key hashes
survive registration. Names use the low 16 bits of the C string length
and omit the terminator. An attached manager without a name emits a zero
length. Use `PropertyKeys::hashes` for an absent manager. Nested maps
assume the same manager as the parent. The adapter has no global registry.

`Player::dirty_properties` optionally borrows the archive's set of edited
maps. The player setter and body reader insert the map once. Reading the
map through the getter, saving it, loading the archive variable directly
or resetting it bypasses this edit. Direct archive saves use option zero.
The XP2 archive vtable at `0x3ade668` resolves the delta methods to the
full load and save operations. Dummy load consumes a temporary map.
Clearing a delta on this variable does nothing. The caller owns archive
registration and change-set lifetime. The variable operations are
available independently of the enclosing player save.

## Evidence and limits

The [function records](functions/player_property_stream.tsv) cover XP2
archive operations, typed setters and their array payload operations.
The player operators and getters retain their existing entries.
The host adapter and the two body call sites add no XP2 addresses.
The evidence includes the pinned Linux module and host in the handoff,
`c6-re/docs/linux-player-tail.md`, `c6-re/docs/linux-unit-wire-variants.md`
and `c6-re/evidence/linux/unit-wire-contracts-variants.json`.
Host virtual targets are `0x3961e50` and `0x3971330`. The stream operators
at `0x3961f20` and `0x3961f40` pass zero. The typed and array framing
comes from host addresses `0x395ef70`, `0x395eff0`, `0x3967da0` and
`0x3968060`.

The adapter handles inline words, wide values, nested typed maps, and
selected owned buffers of booleans, signed and unsigned integers, floats
and 8-bit or 16-bit characters. It preserves array modifiers and raw bytes.
The reader restores the array flag on owned buffers. A nonempty char8
setter stores its terminator. Null, empty and already-owned inputs leave
the payload untouched. Type and modifiers still change. A bool assignment
preserves all but the low byte. C++ owns the storage. Pointer identity,
host allocations and malformed flag combinations are outside the model.
The simulator limits nesting to 64, buffer sizes to 16 MiB and element
counts to 24 bits. The [city stream](city_stream.md) also handles untyped
attribute arrays. Other child containers require separate codecs. Host
name lookup and registration for other owners need bindings.

## Verification

`tests/c6/initialization/player_property_stream.cpp` exercises both player branches, partial
reads, archive edits, scalar bit patterns, strings, nested names, arrays,
rejections and unchanged gameplay and map RNG counters. Offline checks run
after building the property and unit checks.

```sh
python3 -B tests/player_property_stream.py /home/phulin/c6-re
C6_RE_DIR=/home/phulin/c6-re python3 -B tests/unit_stream.py target/cpp/check_unit_stream
```

The two checkpoint 203 captures each matched 43 player tails of 42,448
bytes in aggregate. The test uses trace boundaries after the final
participant component through the end of each player. The prefix is
synthetic and the test derives needed catalog keys from the saved tables.
Each tail loads into a fresh player with a nonempty property map. A saved
agenda sentinel leaves the existing slot untouched after resize, so
reusing one player's agenda list for another would change the comparison.
All 86 archived maps are empty. The unit comparison independently includes
seven nonempty movement maps across 65 units. Nonempty player maps and
the never-alive branch have synthetic coverage only. No original engine
ran and no archived RNG state was compared.
