# Regions and continents

The [function records](functions/regions.tsv) identify the Linux XP2 routines reconstructed from the pinned library. The independent Linux save reader in `c6-re/tools/linux/map_state_audit.py` and the field descriptions in `c6-re/docs/linux-map-state.md` provide evidence for the persistent map records. The matching Civ6 host supplies the ordinary and clockwise translation tables described in [geometry](geometry.md). Its scalar rounding routine at ELF address `0x3c09358` uses signed half steps before floor or ceiling.

## Map integration

Construct `regions::Builder` with the live `wonders::World`. It reads the map, tile areas, terrain definitions, plot impassability, lakes and continent types from that world. The container owns stable region and chokepoint objects. The parallel `owners` array holds borrowed region pointers for each plot. Recalculation clears those pointers before freeing either pool and starting new ID sequences. Individual removals leave any external references for the caller to release. The pools model 16-bit slots and generation counters within normal map sizes. Serialization and physical block allocation are outside this component.

Call `Initialize` before region calculation and bind `analyze_whole_map(Analysis&)` to provide the ordered point list and line endpoints. The native triangulation, merging and graph analysis are still external. Points on a line and points returned by analysis are separate inputs to path validation. Chokepoint initialization sorts axial endpoints for the walk, retains the original endpoint order, takes single-precision steps and excludes both endpoints from the interior list. Resetting a chokepoint requires uninitializing it.

The builder uses the shared `movement::TwoLayer::GenerateInstancePath` with region delegates, a null heuristic, no reuse, no wrapping during the scan and an unreachable destination. Only event 3 increments the plot count. A line linked to just one region stays in the container after its reverse links have been removed.

For continents, supply `areas` in area container order, with plot counts, water, mountain and canyon flags. Call `regions::Builder::Bind(terrain)` after filling the areas. This copies their sizes and water flags into the terrain builder, routes terrain analysis and continent splitting to the region builder and sends continent writes through the live terrain setter. Both builders must share the same plot state and stay alive while the hooks are used. Bind again after replacing the area list. The terrain builder shuffles the types before invoking the splitter. No region or splitter method draws RNG. The native size threshold is strict and equal weights swap during redistribution. When no area passes, the largest positive-sized land area with a nonzero ID enters with one split and the allocation counter still at zero.

The splitter uses three grids of byte marks and a FIFO of axial coordinates. Grid lookup wraps X only. It adds enclosed non-water tiles with at least five neighbors in the area during the padded pass. For a connected area the last visited location in each boundary flood becomes the next seed, stopping on a duplicate. Mark order determines continent writes. Smaller islands use integer axial centroids. A final flood resolves remaining land and lakes. Valid inputs need enough continent types and a boundary for multi-seed selection. The standalone code diagnoses a missing boundary or out-of-range mark instead of reading outside allocated storage. Exhaustion of the native sort depth uses the standard library heap fallback, whose ordering for equal keys at that limit is unverified.

## Verification and open differences

```sh
cmake --build target/cpp --target check_regions
cargo nextest run --locked -E 'test(=regions)'
python3 -B tests/regions.py /home/phulin/c6-re
```

The first two commands run synthetic tests. The optional third command uses the archived 106 × 66 nonwrapping map in `artifacts/linux-placement-metadata/native-1/save.bin` and verifies its SHA-256. The comparison matched all 254 ordered chokepoint interiors and generated IDs using the saved endpoints in slot order.

The same archive lacks the original analysis point list and the map as it was at calculation time. The diagnostic substitutes the union of saved line interiors for point membership and uses saved area-water and impassability flags. This produced 196 regions against 131 saved and matched 2,878 of 6,996 plot region IDs, including unassigned plots. The source of this discrepancy is unresolved. The diagnostic reports ownership separately from the line checks. No engine run, live comparison, continent archive comparison or map-generation parity is claimed.
