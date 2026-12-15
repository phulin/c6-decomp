# Linux XP2 map and plot streams

[Function records](functions/map_stream.tsv) cover the map serializer, contiguous plot records, city attributes, geographic pools, continent records and definition conversions. The [codec](../include/Serialization/MapStream.hpp) borrows the [map instance](map_instance.md), its definition tables and the supplied spans of map size, continent and building hashes in runtime order. Bind a route builder for route types, eras, bridge flags and pillage state.

Map version 4 writes dimensions, latitude limits and wrap flags, followed by the size hash, three independent totals and two arrays of resource counts. Reading initializes the map from geometry before the size and counts arrive. Version 1 discards two old integers just after initialization. The host supplies visibility, units and components through callbacks on the same stream. After visibility, the map reads areas, landmasses and regions, including the separate chokepoint pool. The map reads continents between regions and layouts, then reads plots before units. Layouts begin in version 3 and components in version 4. The component result passes through the map methods. Stream operators return the stream.

## Geography

The current XP2 pool format (0x10001) stores a signed slot before each live record. The high word of a generated ID belongs to the object. Plot links resolve against the low-word slot. The loader preserves each pool's block capacity, generation and ordered free chain. It rejects invalid 16-bit partitions before installing the chain. The native area pool operators at 0x2ced2c0 and 0x2ced440 show the shared field order. Malformed chains that would overwrite live pointers raise local exceptions.

Area reads reset all 64 player rows and resolve yield, resource and improvement counts against the current definition hashes. Area counts use the same world tables as terrain changes, harvest and construction. The map publishes area summaries and landmass sizes before plots are read. Landmass records carry the centroid delta and omit the computed centroid. Regions omit the continent type. The layout pool belongs to the active simulation and includes the reserved zero layout. Each layout stores the lowest plot separately from its ordered 16-bit plot list.

## Plot restoration

The plot vector holds one version and count. Single records have no prefix. Geometry supplies the coordinates. The reader resolves area, landmass and optional region IDs before terrain and feature hashes. Layout indices begin in version 2 and signed appeal in version 4. Versions through 4 use two flag bytes. Versions 3 and 4 override the feature-added flag with an extra boolean. Version 5 consumes a third flag byte but clears volatility. Version 6 retains it. The reflected hills and land adjacency flags stay separate from gameplay queries that consult definitions or neighbors.

The host property branch supports 32-bit and 64-bit inline values and nested typed maps with default options. Named keys are consumed on input. The [shared property adapter](player_property_stream.md) also handles selected raw arrays. The builder's direction and improvement visibility fields project into their corresponding keys. Keep those fields consistent with the dynamic properties when editing both views.

The plot reader only edits properties when the outer count is nonzero. It then detaches the previous city handle without freeing it. When flag 14 is present it allocates a new handle and reads working city, owning city, district, signed player byte and wonder hash. Domain masks, yield effects and resolved district objects require post-load restoration. The saved owned count remains independent of the number of attributes. Reading never runs a purchase or placement action.

Short fields raise local exceptions. Completed fields remain applied in order. Reading the plot vector resizes storage independently of the grid dimensions. Existing coordinates survive, new rows have default coordinates and deleted rows lose their sparse state. The writer uses the stored length. Gameplay requiring a complete grid still needs one plot per cell.

## Evidence and reproduction

The pinned Linux XP2 instructions and DWARF established widths, field order and version branches. The host variant layout uses the supplied Linux Civ6 executable at 0x395ef70, 0x3961e50 and 0x3967da0. The supplied research includes `docs/linux-map-state.md`, `evidence/linux/plot-versions.json` and the independent `tools/linux/map_state_audit.py` reader. The research credits cru121's reference findings under CC BY 4.0.

```sh
cmake --build target/cpp --target check_map_stream
cargo nextest run --locked -E 'test(=map_stream)'
python3 -B tests/map_stream.py /home/phulin/c6-re
```

The [archive check](../tests/map_stream.py) verifies the source checksums, supplies definition hashes, skips external manager ranges and compares the reconstructed header, all five pools, continent vector and complete plot vector byte for byte. It separately compares each plot's signed owner byte and both city IDs on the restored plots. Resource, improvement and yield ordering comes from the captured tables. Other definition ordering is synthetic. The [direct tests](../tests/Serialization/MapStream.cpp) cover earlier versions, truncation, manager order and stream continuation. No original engine runs are involved.

The four archived comparisons matched all 1,639,130 checked stream bytes, including 695,998 plot-vector bytes. Each row is a separate saved state. In the purchase sequence the eighth plot is index 591, with player 0's city 65536 as both owning and working city.

| Archived state | Plots | Plots with city attributes | Plot-vector bytes |
|---|---:|---:|---:|
| Placement | 6,996 | 5,287 | 474,811 |
| Before founding | 1,144 | 0 | 73,644 |
| After founding | 1,144 | 7 | 73,763 |
| After purchase | 1,144 | 8 | 73,780 |
