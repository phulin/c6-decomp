# Unvisited Linux XP2 entries

The [stock walk](graph.md) leaves **106,516** non-excluded addresses
unvisited. Of these, 5,039 have records. Treating the recorded functions
as additional roots reaches 6,596 more and leaves 94,881 outside the
expanded walk. These counts describe reachability. An unvisited function
may still be called through a registration or a scenario-specific binding.

Run `python3 tools/unvisited.py` after [graph_scope.py](../tools/graph_scope.py).
The local `target/graph/unvisited.tsv` takes `outside` and `record-only` rows
of `scope.tsv` with `group != excluded`. The first matching category wins.
Counts use one symbol per RVA after including requirement argument collections.
Library ownership follows the defining namespace even
when the function returns a different library's type.

| Category | RVAs | Typical contents |
|---|---:|---|
| documented | 5,039 | 5,039 implemented |
| std | 30,199 | Shared pointers, containers and callable wrappers |
| eastl | 9,781 | Containers and algorithms |
| effect-factory | 18,594 | Factories, allocators, automatic registration and registry templates |
| catalog | 12,251 | Definitions, collection builders, configuration and globals |
| archive | 11,438 | Tracked variables, streams and serializers |
| static-init | 1,853 | Compiler-generated global initialization and cleanup |
| bindings-output | 3,634 | Lua, cache exports, reporting, formatting and visual state |
| other-template | 6,375 | Remaining shared templates including Types containers, sorting and weighted choice |
| other-shared | 316 | Other shared code including strings and closures |
| metadata | 2,006 | Type information and metadata queries |
| lifecycle-service | 3,732 | Construction, destruction, operators, thunks and services |
| unconfigured-rule | 567 | Remaining effect, collection and requirement methods whose owner lacks a configured rule in registrations.tsv |
| access-adapter | 466 | Remaining getters and object adapters, including calculated values |
| behavior-review | 265 | Remaining named bodies, including short stubs, listeners and alternate implementations |
| **Total** | **106,516** | |

## What could change the estimate

The `role` column preserves the graph coverage screen. Taking
`record-only` or `extra_slots=1` once per absent address adds 27 runtime
and 26 catalog addresses before folding callbacks. Of the runtime
addresses, 8 are non-constructors over 16 bytes. These scenarios are
included in the wider graph estimate.

Outside both scenarios, 193 behavior and 338 access entries exceed
16 bytes. Of these 531, **115** have at least one non-excluded direct
caller, 155 have only excluded callers and 261 have none. The
`callers` column counts direct calls and jumps. A caller can itself be
inactive, and an XP2 override may supersede the base implementation.

These are review priorities. Short forwards, template callbacks and
constructors can carry state or RNG effects, and an unconfigured class
can supply inherited behavior. Names, size, registrations and incomplete
indirect edges cannot establish a count of missing mechanics.
