# Regions and continents

The [region](functions/regions.tsv) and [map analysis](functions/map_analysis.tsv) function records identify the Linux XP2 routines reconstructed from the pinned library. The independent Linux save reader in `c6-re/tools/linux/map_state_audit.py` and the field descriptions in `c6-re/docs/linux-map-state.md` provide evidence for the persistent map records. Its scalar rounding routine at ELF address `0x3c09358` uses signed half steps before floor or ceiling.

## Map changes

The container owns stable region and chokepoint objects. Recalculation clears those pointers before freeing either pool and starting new ID sequences. The pools model 16-bit slots and generation counters within normal map sizes. The region pool uses RecycledIDContainer with eight entries per block. Iteration visits occupied slots in ascending order. MapStream preserves the generation and free-list order.

By default `Calculate` calls `Analysis::AnalyzeWholeMap`. It reads passability and water from the live plots, area IDs from the builder tiles and landmass IDs from the city world. Chokepoint initialization sorts axial endpoints for the walk, retains the original endpoint order, takes single-precision steps and excludes both endpoints from the interior list. Resetting a chokepoint requires uninitializing it.

Only event 3 increments the plot count. A line linked to just one region stays in the container after its reverse links have been removed.

The terrain builder shuffles the types before invoking the splitter. No region or splitter method draws RNG. The native size threshold is strict and equal weights swap during redistribution. When no area passes, the largest positive-sized land area with a nonzero ID enters with one split and the allocation counter still at zero.

The splitter uses three grids of byte marks and a FIFO of axial coordinates. Grid lookup wraps X only. It adds enclosed non-water tiles with at least five neighbors in the area during the padded pass. For a connected area the last visited location in each boundary flood becomes the next seed, stopping on a duplicate. Mark order determines continent writes. Smaller islands use integer axial centroids. A final flood resolves remaining land and lakes. Valid inputs need enough continent types and a boundary for multi-seed selection.

## Map analysis

The pinned Linux XP2 disassembly at `0x2cf5610` clears the points, vertices, merge regions and dual graph before checking for a map. Lines and chains survive successive calls until `Uninitialize` clears all six lists. The analyzer selects the translated circumcircle routine for widths above 106 or heights of at least 67.

Vertices are impassable or water plots, sorted by grid X with even rows first and converted to axial coordinates. Adjacent pairs and triples form small triangulations.

After unit-face pruning, the circumcenters become graph cells connected across shared non-unit edges. The strict coincidence tolerance of 0.001 becomes zero in signed Q8. Radius searches use the live map and current wrap flags. The analyzer removes leaves in successive forward sweeps, marks region nodes, selects minima on connecting paths and removes unmarked intermediate cells.

At `0x2cf70ec` the return value of a logging interface lookup controls gameplay state. Both paths mark regions, find chokepoints and clean the graph. Only the non-null file path continues into repeated `MergeGraphRegions` passes at `0x2cf726a`.

The analysis point set includes each visited plot after stepping, including the final endpoint and visits on lines rejected for mixed interior areas. Accepted lines are unique by ordered endpoint pair. Region validation tests both point membership and the interiors of saved lines. Substituting the union of interiors for the analysis points can split the map differently.

## Evidence

The optional Python comparison verifies the SHA-256 of the private 106 × 66 nonwrapping archive in `artifacts/linux-placement-metadata/native-1/save.bin`. It compares the complete region ownership array and ordered records using the independent map reader.

The earlier diagnostic using saved line interiors and final plot flags produced 196 regions and matched 2,878 of 6,996 plot IDs. The archive does not include the analysis-time map, earlier analysis calls, log-file availability or graph scratch data. The new replay uses three inferred inputs.

* The saved area water and mountain flags approximate water and impassability at analysis time. Four plots in ordinary land areas have a final impassable flag and a saved owner.
* The graph log file is assumed present. With that setting and no prior lines, all 192 generated endpoint pairs occur in the archive. The first pair is at zero-based slot 115.

With those inputs the analyzer appends the remaining **139 lines in order**. All 254 chokepoint IDs, ordered endpoints, interiors and links match. All 131 region IDs, plot counts, area IDs, chokepoint flags and ordered links match. All **6,996 plot owner IDs** match, including unassigned plots.
