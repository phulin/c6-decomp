# Player visibility

[Manager](../include/c6/visibility.hpp) reads the initializer's map, allocation order, alive and ever-alive lists, observer ID and message switch. Initialize it with the dimensions and wrapping of that map. Call `InitializePlayer` after adding each player to the roster. The [implementation](../src/visibility.cpp) stores one visibility instance per allocation slot, with separate fallback views for an absent player and observer 1000.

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

## Evidence and scope

The [function records](functions/visibility.tsv) trace 90 Linux XP2 addresses to [direct C++ checks](../tests/visibility.cpp). One address overlaps the prior plot yield implementation. The evidence combines the pinned Steam build 15296837 symbol table and instruction paths with the local Linux research in `c6-re/docs/native-arena-phase-pipeline-costs.md` and `c6-re/docs/linux-first-contact-cities.md`. The former documents plot state and observer refresh. The latter identifies radius one with delta zero and the visitor defaults used for capital discovery. The tests use synthetic inputs, including a wrapping map. No live or archived engine comparison was run for this component.

The host supplies the definition lookup for unit team visibility and the propagation callback. A resource callback can stand in for the builder. Bind [discovery](discovery.md) for plot contents or supply that callback. Unbound effects omit their downstream work, including discovery subscribers and any movement completion they request. Keep the recipient list stable during callbacks. Sight generation, archive synchronization, rendering and RNG use by external subscribers are outside this component. The tested paths consume no RNG themselves.
