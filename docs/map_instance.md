# Linux XP2 map setup, areas and landmasses

[Function records](functions/map_instance.tsv) cover the two initialization entry points, plot managers, builder access, counts, area and landmass searches, and supporting geometry and visibility routines. Evidence comes from the pinned Linux XP2 instructions and DWARF, the XP2 map virtual table in `c6-re/artifacts/linux-unit-event-effects/combat-queries/defender-vtables.txt` and the save field descriptions in `c6-re/docs/linux-map-state.md`.

## Binding a game

Construct `GameCore::Map::Instance` with the mutable `Map` and the [terrain builder](terrain.md) that share the initializer, city world and plot rules. Keep the borrowed worlds and geometry alive throughout its lifetime. Bind the instance to `Initializer::map_instance` and use the same visibility and starting-grant managers for the initializer and terrain. The constructor installs the region hooks on terrain. Use one such binding per terrain builder. Changing map dimensions invalidates previously borrowed plot references.

[Game initialization](initialization.md) registers the Feature key through a callback and initializes the current dimensions. Script setup initializes again with the script parameters. The grid is constrained to the shared pathfinder's positive dimensions, at most 32,768 per axis. Scripts must resolve these before calling the parameterized entry point. The map-size index and both latitude limits are stored on the grid. The [map stream](map_stream.md) translates the size to a definition hash. Each limit clamps independently to the range from −90 through 90. During a size change, plot count updates before allocation and visibility drops its allocated player views. Equal plot counts retain storage even when the row length changes. The shared visibility implementation controls reuse of individual player views.

Reset clears the map counters and containers, initializes the area and landmass builders, restarts the region builder and resets the start positioner. Formation and trade movement are synchronous hooks. Plot initialization uses the existing [plot views](plot_views.md), assigns coordinates in row order and resets their parallel tables. The city and feature managers reserve slot zero. The surface unit layer is available when components initialize in registration order. The host supplies component bodies, property registration, the initialized signal and map scripts. The separate teardown routine visits components in reverse order. Raw plot queries require a valid dense index and apply no wrapping. The sentinel-checking overloads first reject an exact −9999 on either axis.

Map resource totals count deposits. Getters resolve the type to a collection index and return zero for an unknown definition. Mutators take indices. Multi-tile features contribute once at the lowest member index. The owned plot aggregate changes only by explicit delta. The archived save reports zero despite many owned plots.

## Map layers

[Layer records](functions/map_layers.tsv) cover city attributes, feature layouts, unit grids, territory storage, project resources and [observer visibility](visibility.md). The [direct checks](../tests/GameCore/Map/Instance.cpp) use synthetic data. The Linux map state notes in `c6-re/docs/linux-map-state.md` describe the saved layout indices. Control flow, argument widths and recycling order come from the pinned Linux XP2 instructions. No native comparison was run for these additions.

* `GetCity` returns a component ID only at a city center. A purchased plot can return a purchasing city elsewhere. Keep city attributes and the live district and ownership fields in the same plot rules synchronized. Bind the founding world's plot yields to read live effect objects.
* `CanAccessResourceForProjectProduction` asks the city's owner for owned and then imported resources. Bind this query to `ProjectProduction::can_access_resource` for admission. Project start costs use the separate stockpile check.
* The feature layout view preserves placement order, duplicates and 16-bit indices. Allocation skips the reserved zero slot and reuses explicitly freed indices in reverse release order. The layout view updates its 16-bit minimum on insertion. Queries on the shared lists derive that value on demand. The existing harvest removal routine erases layouts directly, so the order of multiple such erasures is unavailable. Supply the terrain allocation callback when importing a preexisting free list.
* The territory container uses the instance's map, initializes before the external component list and releases after its reverse traversal. This ordering is a local binding choice. Initialization invalidates plot links while retaining records. Reset also drops the records. Unit layers share the starting grants grid. A layered location selects by layer ID even when insertion order differs.

## Geography

Call `GetAreaBuilder().Recalculate()` after supplying plot terrain and impassability. The area search scans dense indices in ascending order and uses the existing pathfinder with an unreachable destination. Water and impassability must both agree across a step. Mountain and canyon flags come from the seed. Only one boundary can expand per subsequent visit, with horizontal edges taking priority. The coastal check uses the previous landmass sizes. Each closed plot with any local river edge contributes one. An improved deposit contributes its resource quantity twice during the area pass, as observed at 0x2cec0e4. Improvement counts remain available to the construction path.

The landmass search then reuses the finder with a water-only predicate. It counts the seed before searching, skips a duplicate join and divides signed coordinate sums by positive plot counts with truncation toward zero. Both pools use independent 16-bit slots and generation counters. Completed calculations refresh the ordered summaries used by [regions](regions.md), terrain, coastal checks and [starting regions](start_regions.md). After manual edits to pool records, use `Areas::Publish` or `Landmasses::Publish` to refresh these summaries. Resources, improvements, wonders and river counts use the live gameplay tables. The map and geography passes draw no random numbers.

## Applying archived plot choices

Use the [script calls](initialization.md#applying-script-choices-to-the-live-map)
to populate a newly initialized grid. The optional offline test takes
the final terrain, feature, layout and resource choices from the
checksummed Linux placement save. It reads water, impassability,
natural wonder and tile count fields from four pinned Base and
Expansion 2 gameplay XML files. It assigns local dense feature indices
to observed hashes and takes resource order from the save header.
It applies terrain first, then single features, explicit layouts and
deposits. The save does not establish the original generation order.

```sh
python3 -B tests/map_instance.py /home/phulin/c6-re --assets /home/phulin/c6-assets-linux
```

The live tables retained the supplied choices. Derived impassability
matched all 6,996 plots. The map matched 5,749 land plots, seven natural
wonders and both totals for each of 52 resources. The 1,031 deposits
included 967 on land. Neither RNG stream advanced. This exercise omits
eligibility checks, event registration, starting positions and numerical
yields. It does not run the original engine or any map script.

## Comparison

```sh
cmake --build target/cpp --target check_map_instance
cargo nextest run --locked -E 'test(=map_instance)'
python3 -B tests/map_instance.py /home/phulin/c6-re
```

The optional Python check verifies the Linux placement save checksum and reads the 106 × 66 map with the independent archive reader. It passes only terrain and impassability into the searches. Saved IDs and aggregate records are used for comparison. Area records here compare ID, count, four bounds and water, mountain and canyon flags. Landmass records compare ID, count, water and both coordinate sums.

| Inputs | Land plots | Areas | Matching plot area IDs | Matching area records | Landmasses | Matching plot landmass IDs | Matching landmass records |
|---|---:|---:|---:|---:|---:|---:|---:|
| Saved terrain and flags | 5,749 | 130 | 5,361 / 6,996 | 17 / 126 | 8 | 6,995 / 6,996 | 6 / 7 |
| Inferred earlier geography | 5,750 | 126 | 6,996 / 6,996 | 126 / 126 | 7 | 6,996 / 6,996 | 7 / 7 |

The save associates one coast tile at Crater Lake with a land area. Four impassable tiles in the same land area contain Ikkil, Devils Tower and two tiles of Torres del Paine. The second check substitutes passable land at those five locations and retains the impassable Vesuvius tile. The feature hashes come from the supplied Linux definitions. This is a hypothesis derived from the discrepancy. The archive lacks the original geography at calculation time. These results do not establish map-generation parity, wonder placement order or a live comparison.
