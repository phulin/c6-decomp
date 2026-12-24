# Player properties and typed values

The pinned XP2 writer at `0x2b4ee00` calls the host serializer at
`0x2b4f429` with option 1. At `0x2b5007f` the reader at `0x2b4f490`
edits the archive variable before calling the host reader with no manager
override. Saved key hashes
survive registration. Names use the low 16 bits of the C string length
and omit the terminator. An attached manager without a name emits a zero
length. Nested maps
assume the same manager as the parent.

The player setter and body reader insert the map once. Reading the
map through the getter, saving it, loading the archive variable directly
or resetting it bypasses this edit. Direct archive saves use option zero.
The XP2 archive vtable at `0x3ade668` resolves the delta methods to the
full load and save operations. Dummy load consumes a temporary map.
Clearing a delta on this variable does nothing. The variable operations are
available independently of the enclosing player save.

## Evidence

The [function records](functions/player_property_stream.tsv) cover XP2
archive operations, typed setters and their array payload operations.
The player operators and getters retain their existing entries.
The evidence includes the pinned Linux module and host in the handoff,
`c6-re/docs/linux-player-tail.md`, `c6-re/docs/linux-unit-wire-variants.md`
and `c6-re/evidence/linux/unit-wire-contracts-variants.json`.
Host virtual targets are `0x3961e50` and `0x3971330`. The stream operators
at `0x3961f20` and `0x3961f40` pass zero. The typed and array framing
comes from host addresses `0x395ef70`, `0x395eff0`, `0x3967da0` and
`0x3968060`.

The reader restores the array flag on owned buffers. A nonempty char8
setter stores its terminator. Null, empty and already-owned inputs leave
the payload untouched. Type and modifiers still change. A bool assignment
preserves all but the low byte. C++ owns the storage. The [city stream](city_stream.md) also handles untyped
attribute arrays. Other child containers require separate codecs.

## Evidence

The two checkpoint 203 captures each matched 43 player tails of 42,448
bytes in aggregate.
Each tail loads into a fresh player with a nonempty property map. A saved
agenda sentinel leaves the existing slot untouched after resize, so
reusing one player's agenda list for another would change the comparison.
All 86 archived maps are empty. The unit comparison independently includes
seven nonempty movement maps across 65 units.
