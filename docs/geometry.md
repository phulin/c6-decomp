# Linux XP2 map geometry

The dense map in `GameCore/Map/IInstance.hpp` owns one plot per rectangular cell. Plot identity and location are the only modeled fields. Coordinates, index arithmetic and axial conversions preserve 32-bit results. Indexing is row-major. Equivalent lookups return the same address during the lifetime of the map and its storage.

## Evidence

The starting points in the supplied c6-re workspace were `docs/linux-geometry.md`, `docs/native-arena-map-coordinate-lookup.md` and `docs/native-arena-map-topology-kernel.md`. The following are Linux XP2 GameCore RVAs from those notes and static inspection of the matching library (SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`). Overloads appear in the order given.

| Map operation | RVAs |
|---|---|
| PlotCoord construction (default, xy, copy, integer vector), SetInvalid | 0x1fcce90, 0x1fe6b30, 0x1fe4d10, 0x2d084f0, 0x1fe5510 |
| Coordinate equality, inequality, assignment of components, addition in place, subtraction | 0x1fe29c0, 0x2127f00, 0x2c482f0, 0x2d027b0, 0x2d03240 |
| Plot getters (x, y, location, index) | 0x20f31b0, 0x20f31c0, 0x1fe2230, 0x2bc8d90 |
| PlotXToX(xy, coordinate), XToPlotX(xy, coordinate) | 0x1fe6c30, 0x2166b00, 0x1fe6c70, 0x2cfc410 |
| Direction x and y (indexed, whole tables) | 0x1fe6c50, 0x1fe6c60, 0x2c482d0, 0x2c482e0 |
| TurnAround, TurnRight, TurnLeft | 0x2424340, 0x28e12c0, 0x28e12e0 |
| GetPlotCount, IsPlot(index, xy, coordinate) | 0x2036a60, 0x2799070, 0x2143670, 0x27993b0 |
| GetPlotIndex(xy, coordinate), GetPlotXY | 0x21436b0, 0x20a8e50, 0x21a3ee0 |
| GetPlot(index, xy, coordinate) | 0x2a49730, 0x2a48a30, 0x2a48ba0 |
| GetPlotAtHex, GetPlotFromDelta, GetPlotFromDeltaWithRangeCheck | 0x2103f80, 0x2104a50, 0x2103f20 |
| GetPlotIndexFromDelta, GetPlotIndexFromDeltaWithRangeCheck | 0x2143600, 0x2143560 |
| GetAdjacentPlot(xy, coordinate), GetAdjacentPlotLocation, GetAdjacentPlotIndex | 0x1fe6bb0, 0x1fe2450, 0x2426a30, 0x2d61480 |
| WrapCoordDifference, GetPlotDelta | 0x2167b50, 0x2166e70 |
| GetDirectionToPlot(xy pairs, coordinates, indices) | 0x26b0ee0, 0x285f8a0, 0x2d613f0 |
| Instance GetPlotDistance(xy pairs, coordinates, indices) | 0x2004e60, 0x2003680, 0x21a38c0 |
| IterateNeighbors, IterateRing, IterateRingClockwise (integer centers) | 0x2a447f0, 0x2a44ad0, 0x2a44d80 |
| IterateNeighbors, IterateRing, IterateRingClockwise (coordinate centers) | 0x2a449e0, 0x2a44c90, 0x2a44f40 |
| IterateNeighbors, IterateRing, IterateRingClockwise (plot pointers) | 0x2a44a50, 0x2a44d00, 0x2a44fb0 |

## Coordinates and plot storage

The native constructors pass two signed components to the base constructor at 0x1fcda00. The C++ named constructors keep `PlotCoord` an aggregate. Use `PlotCoord::Default()` to obtain the native sentinel pair (-9999, -9999). Existing local `PlotCoord{}` expressions still give (0, 0). `FromXY`, `Copy` and `FromInt2` preserve every component bit, including invalid locations. `FromInt2` takes a two-element array. `SetInvalid` overwrites both components.

Native plots hold two signed 16-bit coordinates. The dense model keeps its full-width `location` field for existing consumers. Plot getters narrow each component and sign-extend it to 32 bits. `Plot::GetIndex` accepts the current map explicitly and recomputes the raw index from those components.

Conversion subtracts half the row, rounded down, for axial x and adds the same offset for plot x. One 32-bit overflow matters. The smallest signed row produces a positive offset of 1073741823. The instance distance overloads use the second axial coordinate minus the first and test the two neighboring horizontal copies only when wrap X is enabled. Neither height nor vertical wrapping affects the result.

The x, y, right-turn and left-turn tables begin at 0x3c00480, 0x3c004a0, 0x3c004c0 and 0x3c004e0. Rotation accepts six directions and returns -1 outside this range. Turning around adds three modulo six.

## Different checks at map edges

- Coordinate lookup rejects an exact -9999 in either component before CoordRange (0x243bb00). Lower numbers can still wrap. Negative exact multiples of an axis length range to that length, which fails IsPlot. Raw index conversions skip these checks.
- Both delta queries convert through axial space (0x1fe6c30 and 0x1fe6c70). The pointer query uses normal lookup. The index query tests bounds directly, returning -1 across a seam. Both range checks compare the distance of the supplied delta before converting or wrapping.
- GetAdjacentPlotLocation ranges the destination without checking bounds. Direction -1 copies the input unchanged. GetAdjacentPlotIndex converts even off-map locations to raw indices. GetAdjacentPlot uses checked lookup.
- GetDirectionToPlot uses the sign of the horizontally adjusted axial difference and signed row ordering. Half-width ties survive. GetPlotDelta instead adjusts the plot x difference, converts both ends, then adjusts the reversed axial difference. Both ignore vertical wrapping.

## Ordered visits

The enumerators at 0x2a44850, 0x2a44b30 and 0x2a44de0 use step tables at 0x2f56080, 0x2f560a0 and 0x2f560c0. The matching Civ6 host (SHA-256 `106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`) supplies the ordinary and clockwise translation tables at ELF addresses 0x4678910 and 0x4678960. In direction numbers the ordinary corners are 0, 4, 2, 3, 1, 5 and clockwise corners are 0, 5, 4, 3, 2, 1. The host constructors at 0x2fc1940 and 0x3045d30 preserve the first two components. Only these components reach coordinate lookup in the closures at 0x2a459e0, 0x2a45a40 and 0x2a45aa0.

Each ring emits the corner followed by the intermediate points for that step. A zero-radius ring emits the center. Neighbors starts with the center and emits every ordinary ring through the requested radius. Failed lookups are skipped and duplicate visits survive wrapping. The traversal itself consumes no RNG. A supplied visitor can have effects, nest another traversal or throw.

Coordinate and plot-pointer overloads read both components before copying the supplied visitor into the integer overload. Each integer entry passes its own visitor by reference to the closure. An empty visitor throws only when lookup succeeds. A plot-pointer center must be nonnull.

The neighborhood loop compares the incremented unsigned radius against the inclusive bound. At UINT32_MAX it wraps to zero, emits six coincident corners and resumes at radius one. A normally returning visitor cannot finish that traversal. Tests interrupt the initial visits by exception. The rollover itself follows static inspection of 0x2a449af through 0x2a449c4.

## Checks and limits

The C++ CLI matched 64,785 archived native rows from the b5302ef verification run. They cover 289 validity, 24,736 stateless distance and 39,760 adjacency queries. The instance coordinate and xy methods also matched the 17,040 stateless distance results for 44×26 and 84×54 cylinders. This reuse of stateless outputs does not check the native instance receiver.

A separate comparison with the C++ code at af845e2 matched lookup, delta, direction, distance, adjacency and ordered traversal results over 23,636 center cases. It used all four wrap combinations on 1×1, 2×3, 7×6, 44×26 and 84×54 maps, with every cell and 36 additional coordinate pairs per configuration, including the sentinel and both integer extremes. Traversal radii were 0 through 3. This was a local regression check. The new helper and visitor tests rely on static evidence. No original engine was run for this change.

Map construction is local setup for positive dimensions and a plot count fitting signed 32 bits. Reset, serialization, plot mutations and replacement of the map during traversal are outside this model. Adjacency supports -1 through 5. Direct direction table reads require 0 through 5. The C++ implementation throws for invalid table indices and signed division faults in CoordRange.

## Map generation and edge queries

The [fractal functions](functions/fractal.tsv) use an explicit Random stream.
`Simulation::Fractal::InitializeMap` takes a live terrain builder and uses its dimensions,
wrapping flags and map stream. The caller chooses grain and flags, provides
any rift or hints, and applies sampled heights to terrain. Map scripts remain
external.

XP2 initializes the coarse lattice in column order, then fills midpoints at
each finer spacing. It copies seam samples **before** each pass. The final
interpolation border can therefore differ from the first column or row.
Hints are indexed in row order and replace only the coarse draws. The
hinted entry point clears the polar flag. The percentile search counts
interior heights strictly below each probe.

Ridge seeds draw Y before X and convert X to an axial coordinate. A retry
draws X before Y and keeps X unchanged. Noise consumes one additional draw
for every seed at every interior sample. In the 16×16 seed-2 test, three
seeds take 28 draws, rising to 796 with noise. The direction estimate uses
the six vectors at 0x2f87430, including the repeated last vector. The
simulator rejects impossible retry grids instead of waiting indefinitely.

The edge visitors at 0x2a45030 through 0x2a455f0 canonicalize directions
0, 4 and 5 through the opposite plot, then report the stored side and
neighbor slot in native order. Water and continent searches use the live
plot tables in `GameCore::Map::Instance`. They include the center for nonnegative
ranges and skip missing cells.

These cases use disassembly of the pinned Linux XP2 module and synthetic
C++ tests. No live or archived engine comparisons cover the fractal, edge
or terrain-search results described here.
