# Linux XP2 map and plot streams

[Function records](functions/map_stream.tsv) cover the map serializer, contiguous plot records, city attributes, continent records and definition conversions. The [codec](../include/Serialization/MapStream.hpp) borrows the [map instance](map_instance.md), its definition tables and the supplied spans of map size, continent and building hashes in runtime order. Bind a route builder for route types, eras, bridge flags and pillage state.

Map version 4 writes dimensions, latitude limits and wrap flags, followed by the size hash, three independent totals and two arrays of resource counts. Reading initializes the map from geometry before the size and counts arrive. Version 1 discards two old integers just after initialization. The host supplies the sections for visibility, areas, landmasses, regions, feature layouts, units and components in that order. The callbacks operate on the same stream. Populate the live geographic containers and their lookup tables before returning from the relevant callbacks. The map reads continents between regions and layouts, then reads plots before units. Layouts begin in version 3 and components in version 4. The component result passes through the map methods. Stream operators return the stream.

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

The [archive check](../tests/map_stream.py) verifies the source checksums, supplies pool IDs and definition hashes, skips external manager ranges and compares the reconstructed header, continent vector and complete plot vector byte for byte. It separately compares each plot's signed owner byte and both city IDs on the restored plots. The definition ordering outside the resource table is synthetic. The [direct tests](../tests/Serialization/MapStream.cpp) cover earlier versions, truncation, manager order and stream continuation. No original engine runs are involved.

The four archived comparisons matched all 699,706 checked stream bytes, including 695,998 plot-vector bytes. Each row is a separate saved state. In the purchase sequence the eighth plot is index 591, with player 0's city 65536 as both owning and working city.

| Archived state | Plots | Plots with city attributes | Plot-vector bytes |
|---|---:|---:|---:|
| Placement | 6,996 | 5,287 | 474,811 |
| Before founding | 1,144 | 0 | 73,644 |
| After founding | 1,144 | 7 | 73,763 |
| After purchase | 1,144 | 8 | 73,780 |
