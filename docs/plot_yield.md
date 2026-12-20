# Linux XP2 plot yields

The [plot query records](functions/plot_yield.tsv) and [definition and effect records](functions/plot_definitions.tsv) list the implemented addresses and test limits. The main query, [Rules::GetYield](../src/GameCore/Map/Plot/Yields.cpp), reconstructs `0x2bf5ad0` for live and cached plots. The [header](../include/GameCore/Map/Improvement/Yields.hpp) exposes the original yield index and player arguments. Returns are whole signed units except for the explicitly marked Q8 helpers.

## Callers and inputs

`Rules` borrows the geometry map and ordered definition collections. Its parallel plot vector uses map indices. `WorkerQuery{rules, plots}` can be assigned to `WorkerInputs::get_yield`. It resolves the worker's city index through that plot's coordinates, passes the requested player through unchanged and uses the ordinary calculation. The caller can also refresh `FoodSources::plot_food` in city order with the same callable. Geographic order never breaks scoring ties. The existing worker assignment retains the earlier city index.

All definition arrays, reference rows, duplicates and class lists must use initialized collection order. Supply the actual six global indices in `YieldTypes`. Only six hashes go through `NameToYieldType`, while resolved yield references use their collection index. Direct-index lookups and small-index-or-hash lookups are distinct. The latter take the most recently registered duplicate hash. The city minima of two food and one production, and the drought loss of one, are defaults from the Granary rules snapshot.

Players have a 65-entry slot mapping and separate player pointers. Supply the actual acquired technology and civic state, global nodes, terrain permission counts, acyclic suzerain links, resource unlock masks and visibility layers. The plot owner is a signed byte. Terrain, feature, resource, improvement, wonder and cached appeal are signed shorts. The district pointer represents a resolved instance. Owning cities resolve by owner and city ID. City centers and district lists must include the full population of the queried registry. Building records, player components, district instances, river history, great people timeline, plot effects and worker coordinates are borrowed and must remain alive during use. Empty collections denote known empty inputs.

## Live definition rows and effect subjects

The terrain and feature base lists can borrow initialized `Terrain_YieldChange` and `Feature_YieldChange` rows. XP2 reads the global lists in order, independently of the per-feature collection exposed by `Feature::GetYieldChanges`. The resource and adjacent-feature lists can borrow `Resource_YieldChange` and `Feature_AdjacentYield` rows. They resolve the referenced yield's collection index on each query. A missing reference contributes nothing. Keep all borrowed rows and references alive at stable addresses. Small test maps can also supply resolved values directly.

Resource prerequisite names are optional strings, independent of the technology and civic references. An empty string is present and a null input clears the name. The visibility query and acquisition listeners read a bound reference's collection index, falling back to the supplied numeric index when the corresponding pointer is absent. Set that index to −1 for an absent prerequisite. The acquisition listener additionally checks for a nonnull name on the acquired prerequisite. A supplied numeric index represents both a name and a resolved reference. Terrain validity uses ordered indices. The harvest and improvement validity getters expose borrowed lists without loading the database or changing harvest or builder rules.

The founding manager binds the geometry plot before publishing a yield object to listeners. `GetPlotIndex` uses the supplied owning map and the current coordinates. A missing plot returns index −1 and the default invalid coordinates. `GetPlotYields` copies ordered signed pairs, including duplicates. Direct tests use synthetic definitions and effect subjects. No additional original-engine comparison was run.

## Plot selection and improvement properties

The first virtual call at `0x2bf5b00` tests the final kind against zero. A live plot passes this test. A `CachedPlot` has final kind `0x49ec56a8` and takes the lookup at `0x2bf5b29`. This resolves the input location on the current map before the owner, terrain, index or city attributes are read. An unmappable cached location violates the native input contract and raises an exception here.

Each plot can hold a typed property map. Reads of absent properties return the empty map without creating storage. The root selector `0x7be9ccd7` bypasses the keyed lookup on the const path. The improvement instance borrows its plot. Its validity check tests that pointer even if the improvement type is absent. Only `EditImprovement` returns an editable handle. Keep the owning plot stationary for the lifetime of a handle.

The query reads the following keys in order.

1. The improvement key `0xd9a34c75` accepts a map or keyed vector map (tags 10 and 22).
2. Its `0x877b95f0` entry requires a typed map (tag 10) with a nonnull payload.
3. The last key is the requested definition's hash. The integer conversion reads the low 32 bits for tags 1, 2, 3, 5, 20 and 21. Array flag `0x20000000` and all other tags return zero.

The [plot effects](plot_effects.md) write these same maps. They also populate the city and player modifier lists consulted below.

## Branches and arithmetic

- Wonders and disallowed impassable plots return zero. A non-city district returns zero if incomplete or queried with the natural-only flag. Otherwise it sums all applicable district and building citizen rows. The building location loop has no pillage filter on this path.
- Terrain, feature and visible resource changes take the first matching base row. Six-direction terrain doubling stops at a multiplier of two. A natural wonder replaces terrain. Stored feature changes apply independently. The political owner overrides the fallback player. The visible-resource query follows unlocks, suzerain visibility, effect locks and research prerequisites in that order.
- The outer improvement call requires a matching declared base row. The player helper takes the first base change for a specific yield, applies every adjacency reference, then evaluates technology and civic rows independently. Both can contribute on one row. The wrapper returns zero for unowned improvements. Appeal and improvement properties have their own guards.
- Adjacency reads each neighbor's revealed-resource layer. One tile can add multiple bonuses. Generic district adjacency checks ownership and internal-only status, while a specific district reference has different tests. A matched pillaged improvement enters optional tile output even though it adds no yield. The ordinary plot caller supplies no contribution list, so the temporary modifier call at `0x2a3f0ab` is skipped. When requested, contributions preserve reference order and the supplied manager receives add, read and remove calls.
- Whole operations retain the low 32 bits. Improvement and adjacency sums convert each term into signed Q8. Tile division uses a shifted signed 64-bit numerator and signed division before the final arithmetic shift. Appeal multiplies in 32 bits, truncates signed division by 100, then passes through Q8. The all-yields improvement request normalizes each base row by its own weight. Its adjacency helper normalizes with yield `-1`, returning zero.
- City minima precede stored plot effects and adjacent features. Every matching adjacent feature row adds to the result. District appeal ranges are inclusive. Great-person changes use the raw resource, even if hidden. Flood history, terrain modifiers and distinct city terrain classes follow. Terrain bonuses from neighboring improvements have no pillage check. Drought applies last, including to natural-only food. Loss wraps before the signed clamp. Protective district completion allows replacements. For improvements, the native check resolves the owning city and compares only its numeric ID.

## Evidence and limits

The source was checked against local disassembly of Linux `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. Relevant research in the supplied c6-re workspace includes `docs/linux-plot-yield.md`, `docs/linux-improvement-yield.md`, `docs/linux-yield-prerequisites.md` and `docs/linux-granary-growth.md`. Additional instruction checks covered the adjacency loop at `0x2a3f150`, validity at `0x2a3ff50`, visibility at `0x2b6c6c0`, district replacements at `0x26ad560`, drought protection at `0x288b060` and the supporting queries in the records.

The property path follows `docs/linux-reporting-yield-query-closure.md` and the pinned XP2 instructions at `0x2bf6196` through `0x2bf621a`. For imported operations I checked the supplied Civ6 host (SHA-256 `106d4986567cf60aad787dfac990d089e41775e04b5f40e073f59a3a8ffe74f4`). Its const lookups at `0x395f3b0` and `0x395f480` do not insert. The keyed conversions at `0x39673c0` and `0x39673f0` differ from the XP2 map conversion at `0x28e3e40`. The implementation accepts resolved, unique keys for standard containers. It does not decode saves or emulate foreign property implementations, native storage allocation or archive dirty flags.

Bind [appeal](appeal.md) for live unowned calculations or supply the unowned callback. The caller supplies initialized feature lists, current effects, resolved floodplain rivers and current drought plot lists. Only the adjacency overload accepts hypothetical district changes. Effect dispatch, visibility updates and climate evolution are separate. The plot path has no random draws. External handlers are responsible for their own state changes.

[Direct C++ tests](../tests/GameCore/Map/Plot/Yields.cpp) exercise all recorded entries. `CheckGranary` uses synthetic terrain, worker coordinates and a supplied building completion transition. It reproduces the archived aggregate sequence in `artifacts/linux-granary-growth/native-1/action/granary-turn-*.json` with initial yield 1,024 Q8, food storage 3,839 → 767 → 1,535 Q8, post-growth yield 1,792 Q8 and housing 6 → 8. The test does not establish native tile-level equivalence. No original engine was executed for this batch.
