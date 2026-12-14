# Player visibility

[Manager](../include/GameCore/Map/Player/Visibility/Instance.hpp) reads the initializer's map, allocation order, alive and ever-alive lists, observer ID and message switch. Initialize it with the dimensions and wrapping of that map. Call `InitializePlayer` after adding each player to the roster. The [implementation](../src/GameCore/Map/Player/Visibility/Instance.cpp) stores one visibility instance per allocation slot, with separate fallback views for an absent player and observer 1000.

## Ownership and bounds

The most recently constructed manager registers itself for `GetInstance`. Use this accessor only during that manager's lifetime. The native constructor writes the global at 0x3c06628 and the destructor leaves it untouched. Independent simulator worlds pass their manager directly. Each call to `InitializeCachedValues` replaces the absent-player and observer views in that order. Reacquire both references after a refresh. `Destroy` releases allocated players while preserving the two cached views. The destructor releases the observer, the absent-player view and then the player slots in reverse order. The native map owner calls are at 0x2a47344, 0x2a474b7 and 0x2a4929d. The reverse slot loop is at 0x2bc53c0.

`Instance::Uninitialize` detaches the player and resets the discovery total and its dirty flag. It preserves the discovery bytes, layers and sharing lists. Each layer owns its signed count array. Both sight pointers are rebound after layer growth. Call `OnLayerDesync` after external relocation of either group array and before querying sight. The logical archive tracks field bindings and the component ID. Network delta dispatch is outside this implementation.

Manager coordinate checks compare each unsigned coordinate with its dimension, even for wrapping maps. The unsigned plot overload checks the low 32 bits of width times height. The signed single-argument overload checks a player ID. The instance coordinate queries below use the linear index.

## Sight and discovery

* The two groups have independent signed 16-bit counts. Group 0 tracks own sight and group 1 tracks combined sight. Both read and write the same discovery bytes. Setting a byte invalidates the cached number of revealed hexes. Plot queries return 2 for positive combined sight, otherwise 1 for discovered and 0 for unknown.
* Coordinate queries use the low 32 bits of the linear index. Wrapping applies to adjacency and radius traversal. Read counts outside a layer return zero. Discovery access and count writes require a valid index. Checked storage rejects invalid access where the native code assumes valid input.
* Unit queries require sight at the unit's location. A foreign hidden unit needs detection on the stealth layer. Team visibility requires the exact owner ID. A unit's reveal state also requires discovery of its plot, even for positive sight.
* Discovery of resources, improvements and routes uses independent signed 16-bit memories initialized to -1. The resource getter at `0x2bc1990` also appears in [plot yields](plot_yield.md) with a resolved layer. A [resource builder](resource_reveal.md) gives plot yields and adjacency access to the same live layer. Set `Manager::resources` to this builder to update it on sight changes and sharing.

## Count changes

`Manager::ChangeVisibilityCount` walks the source's outgoing entries in insertion order. Each unblocked player receives the delta once regardless of the entry's reference count. The source also updates its own group. Ordinary counts wrap to signed 16 bits before the manager clamps negatives. Detection counts compare the widened sum against zero before narrowing. The first boolean argument is unused in this build. The second selects the only hidden layer, type 0.

| Transition | Ordered work |
|---|---|
| Gaining sight | Discover if needed, update revealed resource, propagate mask 255, view contents |
| Losing sight | Preserve discovery and propagate mask 255 |
| Only detection changes | Propagate mask 128 |
| Zero delta on an unknown plot with zero sight | Discover, propagate mask 255, view contents with origin -1 |

Only enabled local observer messages propagate. Viewing contents and resource updates run independently of that gate. The return value starts at zero and retains the most recent gain (2), loss (1) or zero-delta discovery (1) across recipients. The per-instance sharing functions only maintain references. The [sharing manager](sight_sharing.md) handles existing sight when a grant or blocker changes.

## Observer changes

Bind `Initializer::map_instance` and call `GameCore::Map::Instance::BindVisibility` on the [autoplay hooks](autoplay.md) used by the processor. The map must outlive those hooks. The processor changes the observer before calling them. A full restore refreshes each known plot in index order with bit 4 cleared, then runs the resource, improvement and route scans in that order. A swap from observer −1 restores the full view. Other swaps compare the two observed states, including changes back to unknown.

Resource restore requires a deposit and distinguishes an unknown resource from an absent one. A remembered type produces an addition and a visibility report even if the current type differs. Route restore requires an exact match. On swap, resources compare remembered types even without a current deposit. Routes require a current route and compare whether each observer remembers that type. Both swaps also check sight state. Message suppression guards refresh and restoration. The separate comparison passes still report differences on swap. None of these passes rewrites memory.

## Propagation

Ordinary sight changes, shared sight and refresh use `Manager::PropagateVisibilityChanges` when the map is bound. A supplied `effects.propagate` overrides this path. `effects.report_block` brackets the plot group even for an empty mask. `effects.report` receives logical event fields, including the source, subject and definition index where applicable. Builder scans use the resource and improvement builders' existing report hooks.

| Mask bit | Ordered queries and effects |
|---|---|
| 1 | Plot, then fallout if present. Fallout receives visible or unknown. |
| 2 | Feature. A first non-unknown sighting of an undiscovered natural wonder completes the source's movement before the wonder report. Discovery itself runs later. |
| 4 | Remembered resource |
| 8 | Current improvement, current route and national park |
| 16 | District component ID |
| 32 | Completed buildings at the location followed by queued constructions |
| 64 | City center component ID |
| 128 | Unit reports in layer order. Each layer snapshots its own occupants and resolves their current unit visibility separately. |

Bind the map's fallout, route and national park managers for their queries. Movement completion uses `effects.complete_movement` or the discovery contact manager's operation lookup. The observer defaults used by refresh exclude first discovery. A live map supplies unit definitions unless overridden. Host event translation, presentation and archive synchronization are outside this implementation.

The [map layer records](functions/map_layers.tsv) and [tests](../tests/GameCore/Map/Instance.cpp) cover the masks, component order, source identity, callback-driven unit removal and observer switches. The research in `c6-re/docs/native-arena-phase-pipeline-costs.md` identifies the restoration passes and reporting families. Additional branches and swap conditions follow the pinned Linux XP2 instructions. These new checks are synthetic.

## Evidence and scope

The [function records](functions/visibility.tsv) trace Linux XP2 addresses to [direct C++ checks](../tests/GameCore/Map/Player/Visibility/Instance.cpp). One address overlaps the prior plot yield implementation. The evidence combines the pinned Steam build 15296837 symbol table and instruction paths with the local Linux research in `c6-re/docs/native-arena-phase-pipeline-costs.md` and `c6-re/docs/linux-first-contact-cities.md`. The former documents plot state and observer refresh. The latter identifies radius one with delta zero and the visitor defaults used for capital discovery. The tests use synthetic inputs, including a wrapping map. No live or archived engine comparison was run for this component.

A resource callback can stand in for the builder. Bind [discovery](discovery.md) for plot contents or supply that callback. Unbound effects omit their downstream work, including discovery subscribers and any movement completion they request. Keep the recipient list stable during callbacks. Sight generation, archive synchronization, rendering and RNG use by external subscribers are outside this component. The tested paths consume no RNG themselves.
