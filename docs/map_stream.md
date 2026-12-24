# Linux XP2 map and plot streams

[Function records](functions/map_stream.tsv) cover the map serializer, contiguous plot records, city attributes, geographic pools, continent records, unit layers, component envelopes and definition conversions.

Map version 4 writes dimensions, latitude limits and wrap flags, followed by the size hash, three independent totals and two arrays of resource counts. Reading initializes the map from geometry before the size and counts arrive. Version 1 discards two old integers just after initialization. After visibility, the map reads areas, landmasses and regions, including the separate chokepoint pool. The map reads continents between regions and layouts, then reads plots before units. Layouts begin in version 3 and components in version 4. The component result passes through the map methods. Stream operators return the stream.

## Visibility

[Visibility records](functions/visibility.tsv) store the explicit sight layers, revealed plots, outgoing grants and blockers in allocated player order. The [Game reader](game_stream.md) loads indexed visibility views before allocating players. After the player records, Game calls `RecalculateOutgoingVisibility` once to rebuild combined counts before global AI.

## Geography

The current XP2 pool format (0x10001) stores a signed slot before each live record. The high word of a generated ID belongs to the object. Plot links resolve against the low-word slot. The loader preserves each pool's block capacity, generation and ordered free chain. It rejects invalid 16-bit partitions before installing the chain. The native area pool operators at 0x2ced2c0 and 0x2ced440 show the shared field order. Malformed chains that would overwrite live pointers raise local exceptions.

Area reads reset all 64 player rows and resolve yield, resource and improvement counts against the current definition hashes. The map publishes area summaries and landmass sizes before plots are read. Landmass records carry the centroid delta and omit the computed centroid. Regions omit the continent type. The layout pool belongs to the active simulation and includes the reserved zero layout. Each layout stores the lowest plot separately from its ordered 16-bit plot list.

## Unit layers and map components

UnitContainer v1 stores dimensions and layers in insertion order. The reader uses AddLayer, Clear and the v1 grid reader on each incoming layer. Full map initialization first clears existing grids. Each grid restores the allocation count and maximum, then the indexed cells and ordered ComponentIDs. The plot byte for layer zero remains independent of the occupant lists.

The component envelope dispatches each name to a live owner in the XP2 map registry. The six stock names are Route, Feature, River, Terrain, Territories and TerritoryBuilder. The builder inherits the empty base payload. Unregistered names advance by the recorded size, as in the Linux reader.

Feature reads restore plot yields, eruption histories, sparse volcano data and ice. The manager rebuilds the terrain lookup, marks volatile ice and recomputes susceptible plots. An installed climate manager owns its ice records. Shutdown detaches them. Otherwise terrain can own the sites. Yield entries need one plot per allocated value. River reads append owned rows in saved order and restore both sparse lookup tables. Terrain reads all six vectors. Territories use the recycled pool and restore every plot link.

## Plot restoration

The plot vector holds one version and count. Single records have no prefix. The reader resolves area, landmass and optional region IDs before terrain and feature hashes. Layout indices begin in version 2 and signed appeal in version 4. Versions through 4 use two flag bytes. Versions 3 and 4 override the feature-added flag with an extra boolean. Version 5 consumes a third flag byte but clears volatility. Version 6 retains it. The reflected hills and land adjacency flags stay separate from gameplay queries that consult definitions or neighbors.

Named keys are consumed on input. The builder's direction and improvement visibility fields project into their corresponding keys.

The plot reader only edits properties when the outer count is nonzero. It then detaches the previous city handle without freeing it. When flag 14 is present it allocates a new handle and reads working city, owning city, district, signed player byte and wonder hash. Domain masks, yield effects and resolved district objects require post-load restoration. The saved owned count remains independent of the number of attributes. Reading never runs a purchase or placement action.

Short fields raise local exceptions. Completed fields remain applied in order. Reading the plot vector resizes storage independently of the grid dimensions. Existing coordinates survive, new rows have default coordinates and deleted rows lose their sparse state. The writer uses the stored length.

## Evidence and reproduction

The pinned Linux XP2 instructions and DWARF established widths, field order and version branches. The host variant layout uses the supplied Linux Civ6 executable at 0x395ef70, 0x3961e50 and 0x3967da0. The research credits cru121's reference findings under CC BY 4.0.

All four maps matched byte for byte across 5,431,579 bytes, including 695,998 plot-vector bytes and 3,470,967 visibility bytes. Each row is a separate saved state. In the purchase sequence the eighth plot is index 591, with player 0's city 65536 as both owning and working city.

| Archived state | Plots | Plots with city attributes | Plot-vector bytes | Unit bytes | Component bytes | Visibility bytes | Map bytes |
|---|---:|---:|---:|---:|---:|---:|---:|
| Placement | 6,996 | 5,287 | 474,811 | 18,856 | 163,290 | 3,318,195 | 4,693,980 |
| Before founding | 1,144 | 0 | 73,644 | 96 | 46,360 | 50,924 | 245,792 |
| After founding | 1,144 | 7 | 73,763 | 80 | 46,360 | 50,924 | 245,895 |
| After purchase | 1,144 | 8 | 73,780 | 80 | 46,360 | 50,924 | 245,912 |
