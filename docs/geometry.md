# Linux XP2 map geometry

The dense map in `geometry.hpp` owns one plot per rectangular cell. Plot identity and location are the only modeled fields. Coordinates, index arithmetic and axial conversions preserve 32-bit results. Indexing is row-major. Equivalent lookups return the same address during the lifetime of the map and its storage.

## Evidence

The starting points in the supplied c6-re workspace were `docs/linux-geometry.md`, `docs/native-arena-map-coordinate-lookup.md` and `docs/native-arena-map-topology-kernel.md`. The following are Linux XP2 GameCore RVAs from those notes and static inspection of the matching library (SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`). Overloads appear in the order given.

| Map operation | RVAs |
|---|---|
| GetPlotCount, IsPlot(index, xy, coordinate) | 0x2036a60, 0x2799070, 0x2143670, 0x27993b0 |
| GetPlotIndex(xy, coordinate), GetPlotXY | 0x21436b0, 0x20a8e50, 0x21a3ee0 |
| GetPlot(index, xy, coordinate) | 0x2a49730, 0x2a48a30, 0x2a48ba0 |
| GetPlotAtHex, GetPlotFromDelta, GetPlotFromDeltaWithRangeCheck | 0x2103f80, 0x2104a50, 0x2103f20 |
| GetPlotIndexFromDelta, GetPlotIndexFromDeltaWithRangeCheck | 0x2143600, 0x2143560 |
| GetAdjacentPlot(xy, coordinate), GetAdjacentPlotLocation, GetAdjacentPlotIndex | 0x1fe6bb0, 0x1fe2450, 0x2426a30, 0x2d61480 |
| WrapCoordDifference, GetPlotDelta | 0x2167b50, 0x2166e70 |
| GetDirectionToPlot(xy pairs, coordinates, indices), GetPlotDistance(indices) | 0x26b0ee0, 0x285f8a0, 0x2d613f0, 0x21a38c0 |
| IterateNeighbors, IterateRing, IterateRingClockwise (integer centers) | 0x2a447f0, 0x2a44ad0, 0x2a44d80 |

## Different checks at map edges

- Coordinate lookup rejects an exact -9999 in either component before CoordRange (0x243bb00). Lower numbers can still wrap. Negative exact multiples of an axis length range to that length, which fails IsPlot. Raw index conversions skip these checks.
- Both delta queries convert through axial space (0x1fe6c30 and 0x1fe6c70). The pointer query uses normal lookup. The index query tests bounds directly, returning -1 across a seam. Both range checks compare the distance of the supplied delta before converting or wrapping.
- GetAdjacentPlotLocation ranges the destination without checking bounds. Direction -1 copies the input unchanged. GetAdjacentPlotIndex converts even off-map locations to raw indices. GetAdjacentPlot uses checked lookup.
- GetDirectionToPlot uses the sign of the horizontally adjusted axial difference and signed row ordering. Half-width ties survive. GetPlotDelta instead adjusts the plot x difference, converts both ends, then adjusts the reversed axial difference. Both ignore vertical wrapping.

## Ordered visits

The enumerators at 0x2a44850, 0x2a44b30 and 0x2a44de0 use step tables at 0x2f56080, 0x2f560a0 and 0x2f560c0. The matching Civ6 host (SHA-256 `106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`) supplies the ordinary and clockwise translation tables at ELF addresses 0x4678910 and 0x4678960. In direction numbers the ordinary corners are 0, 4, 2, 3, 1, 5 and clockwise corners are 0, 5, 4, 3, 2, 1. The host constructors at 0x2fc1940 and 0x3045d30 preserve the first two components. Only these components reach coordinate lookup in the closures at 0x2a459e0, 0x2a45a40 and 0x2a45aa0.

Each ring emits the corner followed by the intermediate points for that step. A zero-radius ring emits the center. Neighbors starts with the center and emits every ordinary ring through the requested radius. Failed lookups are skipped and duplicate visits survive wrapping. The traversal itself consumes no RNG. A supplied visitor can have effects, nest another traversal or throw.

## Limits

The new queries have direct unit tests and static evidence only. Earlier live checks of stateless distance and adjacency do not verify them. The constructor is local setup for an initialized map with positive dimensions and a plot count fitting signed 32 bits. Reset, serialization, plot mutations and replacement of the map during traversal are outside this model. Direction inputs are limited to -1 through 5. Traversal targets gameplay radii and excludes the native unsigned neighborhood counter rollover at UINT32_MAX.
