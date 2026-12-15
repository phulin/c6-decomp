# Linux XP2 map and plot streams

[Function records](functions/map_stream.tsv) cover the map serializer, contiguous plot records, city attributes, geographic pools, continent records, unit layers, component envelopes and definition conversions. The [codec](../include/Serialization/MapStream.hpp) borrows the [map instance](map_instance.md), its definition tables and the supplied spans of map size, continent and building hashes in runtime order. Bind a route builder for route types, eras, bridge flags and pillage state.

Map version 4 writes dimensions, latitude limits and wrap flags, followed by the size hash, three independent totals and two arrays of resource counts. Reading initializes the map from geometry before the size and counts arrive. Version 1 discards two old integers just after initialization. The map restores visibility for the supplied allocation order. After visibility, the map reads areas, landmasses and regions, including the separate chokepoint pool. The map reads continents between regions and layouts, then reads plots before units. Layouts begin in version 3 and components in version 4. The component result passes through the map methods. Stream operators return the stream.

## Visibility

[Visibility records](functions/visibility.tsv) store the explicit sight layers, revealed plots, outgoing grants and blockers in allocated player order. A standalone map needs the player allocation before initialization. The [Game reader](game_stream.md) loads indexed visibility views before allocating players. Allocation binds the saved slots to the live roster. After the player records, Game calls `RecalculateOutgoingVisibility` once to rebuild combined counts before global AI. The archive check compares the 3,470,967 visibility bytes and independently derives the visible counts from each player's sight, grants and blockers.

## Geography

The current XP2 pool format (0x10001) stores a signed slot before each live record. The high word of a generated ID belongs to the object. Plot links resolve against the low-word slot. The loader preserves each pool's block capacity, generation and ordered free chain. It rejects invalid 16-bit partitions before installing the chain. The native area pool operators at 0x2ced2c0 and 0x2ced440 show the shared field order. Malformed chains that would overwrite live pointers raise local exceptions.

Area reads reset all 64 player rows and resolve yield, resource and improvement counts against the current definition hashes. Area counts use the same world tables as terrain changes, harvest and construction. The map publishes area summaries and landmass sizes before plots are read. Landmass records carry the centroid delta and omit the computed centroid. Regions omit the continent type. The layout pool belongs to the active simulation and includes the reserved zero layout. Each layout stores the lowest plot separately from its ordered 16-bit plot list.

## Unit layers and map components

UnitContainer v1 stores dimensions and layers in insertion order. The reader uses AddLayer, Clear and the v1 grid reader on each incoming layer. A direct read retains omitted layers. Full map initialization first clears existing grids. Each grid restores the allocation count and maximum, then the indexed cells and ordered ComponentIDs. The plot byte for layer zero remains independent of the occupant lists. Local checks reject grid size mismatches and out-of-range cell indices.

The component envelope dispatches each name to a live owner in the XP2 map registry. Initialize the registry before loading a populated map. Standalone maps without a registry emit an empty envelope. The six stock names are Route, Feature, River, Terrain, Territories and TerritoryBuilder. The builder inherits the empty base payload. Unregistered names advance by the recorded size, as in the Linux reader. The host checks known blocks for exact consumption. Supply the ordered hashes of volcanoes, rivers, events, lowlands, deserts, mountains and terrain classes through the map stream.

Feature reads restore plot yields, eruption histories, sparse volcano data and ice. The manager rebuilds the terrain lookup, marks volatile ice and recomputes susceptible plots. An installed climate manager owns its ice records. When RandomEvents is registered, map initialization binds its volcano collections before Feature resets the archive fields. Shutdown detaches them. Otherwise terrain can own the sites. Yield entries need one plot per allocated value. River reads append owned rows in saved order and restore both sparse lookup tables. Reset the model before loading an independent world into a reused registry. Terrain reads all six vectors. Territories use the recycled pool and restore every plot link.

## Plot restoration

The plot vector holds one version and count. Single records have no prefix. Geometry supplies the coordinates. The reader resolves area, landmass and optional region IDs before terrain and feature hashes. Layout indices begin in version 2 and signed appeal in version 4. Versions through 4 use two flag bytes. Versions 3 and 4 override the feature-added flag with an extra boolean. Version 5 consumes a third flag byte but clears volatility. Version 6 retains it. The reflected hills and land adjacency flags stay separate from gameplay queries that consult definitions or neighbors.

The host property branch supports 32-bit and 64-bit inline values and nested typed maps with default options. Named keys are consumed on input. The [shared property adapter](player_property_stream.md) also handles selected raw arrays. The builder's direction and improvement visibility fields project into their corresponding keys. Keep those fields consistent with the dynamic properties when editing both views.

The plot reader only edits properties when the outer count is nonzero. It then detaches the previous city handle without freeing it. When flag 14 is present it allocates a new handle and reads working city, owning city, district, signed player byte and wonder hash. Domain masks, yield effects and resolved district objects require post-load restoration. The saved owned count remains independent of the number of attributes. Reading never runs a purchase or placement action.

Short fields raise local exceptions. Completed fields remain applied in order. Reading the plot vector resizes storage independently of the grid dimensions. Existing coordinates survive, new rows have default coordinates and deleted rows lose their sparse state. The writer uses the stored length. Gameplay requiring a complete grid still needs one plot per cell.

## Evidence and reproduction

The pinned Linux XP2 instructions and DWARF established widths, field order and version branches. The host variant layout uses the supplied Linux Civ6 executable at 0x395ef70, 0x3961e50 and 0x3967da0. The supplied research includes `docs/linux-map-state.md`, `evidence/linux/plot-versions.json` and the independent `tools/linux/map_state_audit.py` reader. The research credits cru121's reference findings under CC BY 4.0.

```sh
cmake --build target/cpp --target check_map_stream check_game_stream
cargo nextest run --locked -E 'test(=map_stream) or test(=game_stream)'
python3 -B tests/map_stream.py /home/phulin/c6-re --game-check target/cpp/check_game_stream
```

The [archive check](../tests/map_stream.py) verifies the source checksums, supplies definition hashes and player order and compares each map byte for byte. This includes every unit layer and all six component blocks. For each plot it also checks the rebuilt visibility counts, total occupants, volcano lookup, river count, territory ID, signed owner byte and both city IDs. Resource, improvement and yield ordering comes from the captured tables, as does feature ordering when territories are present. Other definition ordering is synthetic. The [direct tests](../tests/Serialization/MapStream.cpp) cover earlier versions, truncation, manager order and stream continuation. No original engine runs are involved.

All four maps matched byte for byte across 5,431,579 bytes, including 695,998 plot-vector bytes and 3,470,967 visibility bytes. The optional Game check also matched the placement capture from Context byte zero through Map at offset 4,695,864. It stopped before Religion and player allocation. Each row is a separate saved state. In the purchase sequence the eighth plot is index 591, with player 0's city 65536 as both owning and working city.

| Archived state | Plots | Plots with city attributes | Plot-vector bytes | Unit bytes | Component bytes | Visibility bytes | Map bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| Placement | 6,996 | 5,287 | 474,811 | 18,856 | 163,290 | 3,318,195 | 4,693,980 |
| Before founding | 1,144 | 0 | 73,644 | 96 | 46,360 | 50,924 | 245,792 |
| After founding | 1,144 | 7 | 73,763 | 80 | 46,360 | 50,924 | 245,895 |
| After purchase | 1,144 | 8 | 73,780 | 80 | 46,360 | 50,924 | 245,912 |
