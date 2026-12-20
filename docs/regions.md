# Regions and continents

The [region](functions/regions.tsv) and [map analysis](functions/map_analysis.tsv) function records identify the Linux XP2 routines reconstructed from the pinned library. The independent Linux save reader in `c6-re/tools/linux/map_state_audit.py` and the field descriptions in `c6-re/docs/linux-map-state.md` provide evidence for the persistent map records. The matching Civ6 host supplies the ordinary and clockwise translation tables described in [geometry](geometry.md). Its scalar rounding routine at ELF address `0x3c09358` uses signed half steps before floor or ceiling.

## Map integration

Construct `GameCore::Map::Region::Builder` with the live `Simulation::Wonders::World`. It reads the map, tile areas, terrain definitions, plot impassability, lakes and continent types from that world. The container owns stable region and chokepoint objects. The parallel `owners` array holds borrowed region pointers for each plot. Recalculation clears those pointers before freeing either pool and starting new ID sequences. Individual removals leave any external references for the caller to release. The pools model 16-bit slots and generation counters within normal map sizes. The region pool uses RecycledIDContainer with eight entries per block. Iteration visits occupied slots in ascending order. MapStream preserves the generation and free-list order. Chokepoints still use the simulator slot pool.

Call `Initialize` before calculation. By default `Calculate` calls `Analysis::AnalyzeWholeMap`. It reads passability and water from the live plots, area IDs from the builder tiles and landmass IDs from the city world. The optional `analyze_whole_map` callback can override that stage in fixtures. Chokepoint initialization sorts axial endpoints for the walk, retains the original endpoint order, takes single-precision steps and excludes both endpoints from the interior list. Resetting a chokepoint requires uninitializing it.

The builder uses the shared `GameCore::Pathfinder::TwoLayer::GenerateInstancePath` with region delegates, a null heuristic, no reuse, no wrapping during the scan and an unreachable destination. Only event 3 increments the plot count. A line linked to just one region stays in the container after its reverse links have been removed.

For continents, supply `areas` in area container order, with plot counts, water, mountain and canyon flags. Call `GameCore::Map::Region::Builder::Bind(terrain)` after filling the areas. This copies their sizes and water flags into the terrain builder, routes terrain analysis and continent splitting to the region builder and sends continent writes through the live terrain setter. Both builders must share the same plot state and stay alive while the hooks are used. Bind again after replacing the area list. The terrain builder shuffles the types before invoking the splitter. No region or splitter method draws RNG. The native size threshold is strict and equal weights swap during redistribution. When no area passes, the largest positive-sized land area with a nonzero ID enters with one split and the allocation counter still at zero.

The splitter uses three grids of byte marks and a FIFO of axial coordinates. Grid lookup wraps X only. It adds enclosed non-water tiles with at least five neighbors in the area during the padded pass. For a connected area the last visited location in each boundary flood becomes the next seed, stopping on a duplicate. Mark order determines continent writes. Smaller islands use integer axial centroids. A final flood resolves remaining land and lakes. Valid inputs need enough continent types and a boundary for multi-seed selection. The standalone code diagnoses a missing boundary or out-of-range mark instead of reading outside allocated storage. Exhaustion of the native sort depth uses the standard library heap fallback, whose ordering for equal keys at that limit is unverified.

## Map analysis

The pinned Linux XP2 disassembly at `0x2cf5610` clears the points, vertices, merge regions and dual graph before checking for a map. Lines and chains survive successive calls until `Uninitialize` clears all six lists. The analyzer selects the translated circumcircle routine for widths above 106 or heights of at least 67. The standalone selector lives on the analysis object.

Vertices are impassable or water plots, sorted by grid X with even rows first and converted to axial coordinates. Adjacent pairs and triples form small triangulations. A merge pass joins neighboring triangulations from the lowest visible edge upward, deletes edges by the strict incircle test and carries an odd last region forward. The code uses the incident edge list in ascending vertex order for candidate lookup. Native scratch matrices and allocator details are omitted.

After unit-face pruning, the circumcenters become graph cells connected across shared non-unit edges. The strict coincidence tolerance of 0.001 becomes zero in signed Q8. Radius searches use the live map and current wrap flags. The analyzer removes leaves in successive forward sweeps, marks region nodes, selects minima on connecting paths and removes unmarked intermediate cells.

At `0x2cf70ec` the return value of a logging interface lookup controls gameplay state. Both paths mark regions, find chokepoints and clean the graph. Only the non-null file path continues into repeated `MergeGraphRegions` passes at `0x2cf726a`. Set `analysis.graph_log_available` to represent that path. It defaults to false. Diagnostic output is omitted.

The analysis point set includes each visited plot after stepping, including the final endpoint and visits on lines rejected for mixed interior areas. Accepted lines are unique by ordered endpoint pair. Region validation tests both point membership and the interiors of saved lines. Substituting the union of interiors for the analysis points can split the map differently.

## Verification

```sh
cmake --build target/cpp --target check_regions
cargo nextest run --locked -E 'test(=regions)'
python3 -B tests/regions.py /home/phulin/c6-re
```

The focused C++ suite uses synthetic cases for both graph branches, repeated analysis and the ranged selection. The optional Python comparison verifies the SHA-256 of the private 106 × 66 nonwrapping archive in `artifacts/linux-placement-metadata/native-1/save.bin`. It compares the complete region ownership array and ordered records using the independent map reader.

The earlier diagnostic using saved line interiors and final plot flags produced 196 regions and matched 2,878 of 6,996 plot IDs. The archive does not include the analysis-time map, earlier analysis calls, log-file availability or graph scratch data. The new replay uses three inferred inputs.

* The saved area water and mountain flags approximate water and impassability at analysis time. Four plots in ordinary land areas have a final impassable flag and a saved owner. The test derives passability independently of expected owner IDs.
* The graph log file is assumed present. With that setting and no prior lines, all 192 generated endpoint pairs occur in the archive. The first pair is at zero-based slot 115.
* Supply the first 115 ordered endpoint pairs as retained lines. Several of these endpoints are passable on the saved map. The earlier state that produced them is unknown.

With those inputs the analyzer appends the remaining **139 lines in order**. All 254 chokepoint IDs, ordered endpoints, interiors and links match. All 131 region IDs, plot counts, area IDs, chokepoint flags and ordered links match. All **6,996 plot owner IDs** match, including unassigned plots. The supplied prefix is not independent evidence of line generation. This is an archived comparison with inferred setup, without a live engine run or a claim of map generation or continent parity.
