# Unvisited Linux XP2 entries

The [stock walk](graph.md) leaves **106,553** non-excluded addresses
unvisited. Of these, 3,937 already have records, 6,661 more become reachable
when those records are roots, and 95,955 remain outside that expanded walk.
For simulation with externally chosen orders and supplied rule data, start
with the **80** larger runtime candidates exposed by the two sensitivity
scenarios. Budget further checks in the hundreds. There is no evidence here
for adding tens of thousands of gameplay functions.

Run `python3 tools/unvisited.py` after [graph_scope.py](../tools/graph_scope.py).
The local `target/graph/unvisited.tsv` takes `outside` and `record-only` rows
of `scope.tsv` with `group != excluded`. The first matching category wins.
Counts use one symbol per RVA and the 16,511 implemented / 42 partial
record snapshot. Library ownership follows the defining namespace even
when the function returns a different library's type.

| Category | RVAs | Typical contents |
|---|---:|---|
| documented | 3,937 | 3,910 implemented and 27 partial |
| std | 30,208 | Shared pointers, containers and callable wrappers |
| eastl | 9,781 | Containers and algorithms |
| effect-factory | 18,594 | Factories, allocators, automatic registration and registry templates |
| catalog | 12,489 | Definitions, collection builders, configuration and globals |
| archive | 11,459 | Tracked variables, streams and serializers |
| static-init | 1,853 | Compiler-generated global initialization and cleanup |
| bindings-output | 3,687 | Lua, cache exports, reporting, formatting and visual state |
| other-template | 6,411 | Remaining shared templates including Types containers, sorting and weighted choice |
| other-shared | 317 | Other shared code including strings and closures |
| metadata | 2,111 | Type information and metadata queries |
| lifecycle-service | 4,057 | Construction, destruction, operators, thunks and services |
| unconfigured-rule | 672 | Remaining effect, collection and requirement methods whose owner lacks a configured rule in registrations.tsv |
| access-adapter | 634 | Remaining getters and object adapters, including calculated values |
| behavior-review | 343 | Remaining named bodies, including short stubs, listeners and alternate implementations |
| **Total** | **106,553** | |

## What could change the estimate

The `role` column preserves the separate graph coverage screen. Taking
`record-only` **or** `extra_slots=1` once per absent address adds **482
runtime and 196 catalog** candidates before folding helpers. Of the 482,
80 are non-constructors over 16 bytes. These scenarios are already included
in the wider graph estimate. Some paths come from loading streams, such as
`0x2bc1060` through the visibility manager reader. Others are worth checking
against live bindings. Recorded `GetMoveToPath` calls `0x26b0db0` at
`0x26b0098`. That wrapper calls recorded `TestMoveTo` at `0x2948a30`, while
the [caller record](functions/formation_trade_state.tsv) lists a supplied test.

Outside **both** scenarios, 214 behavior and 363 access entries exceed
16 bytes. For these 577 the `callers` column counts incoming direct calls
or jumps by source category. **134** have at least one non-excluded caller,
161 have only excluded callers and 282 have none. Check the first group
for indirect entry paths, then inspect disconnected queries like
`CanSeeDisplacedPlot` at `0x2c47a60` if needed by live callers.
A caller can itself be inactive. For instance `CheckResourceRevealed`
at `0x2844180` is called by listener `0x28493a0`, whose trigger has zero
definitions in `boosts.tsv`. Base `BuildImprovement::CanStart` at
`0x2d972f0` also has a reached, recorded XP2 override at `0x2dc2230`.

These are review priorities. Short forwards, template callbacks and
constructors can carry state or RNG effects, and an unconfigured class
can supply inherited behavior. Names, size, registrations and incomplete
indirect edges cannot establish a count of missing mechanics.
