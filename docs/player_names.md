# Player citizen names

[Function records](functions/player_names.tsv) · [Tests](../tests/c6/initialization/player_names.cpp)

The supplied Linux research lists the player writer in
`linux-save-normalization/serialization-write-functions.dwarf.txt` and
the initializer in `linux-runtime/initialize-dwarf.txt`. The pinned XP2
implementation distinguishes this player component from the global game
name manager.

Construct `initialization::NameManager` once per player with the same
`StartingGrants` used for unit creation. Supply the civilization's name
keys in the same order as the female and modern flags on `GrantPlayer::names`.
Keep those strings alive while the manager is in use. The name selector
increments the same signed counters that spies and archaeologists use.
Exact duplicate keys resolve to the first matching row.

Call `Initialize` during player startup. It assigns the archive ID, clears
usage and pads to the current collection size for major civilizations.
`Uninitialize` drops the ID and retains usage. Pass the live manager via
`PlayerRecords::name_manager` to restore the name component immediately
after districts. The surrounding player stream still delegates unbound
components to the host.

Version 2 stores a signed version, a count and a second length on the
array of signed 16-bit counters. Version 1 also has an earlier array
that the engine consumes and discards. The outer count sets the vector
size. The inner length controls the amount of input consumed. Excess
values are skipped, and missing values stay zero. Padding after load
never truncates a larger saved collection.

Run the optional offline comparison with
`target/cpp/check_player_names /home/phulin/c6-re/artifacts`. It locates
the component using the [district record sizes](district_stream.md)
in the Granary and Campus snapshots. All 32 components matched byte for
byte, covering 1,664 bytes with either zero or 40 saved counters.
Version 1, unequal counts, lookup,
rejection and RNG checks use synthetic inputs.
