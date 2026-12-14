# Rivers and floodplains

The [river model](../include/GameCore/Map/River/Manager.hpp) shares each instance with [map turns](map_turn.md), [district placement](district_placement.md), [random events](random_events.md) and Breach Dam. The [function records](functions/rivers.tsv) link individual Linux XP2 addresses to the [direct checks](../tests/GameCore/Map/River/Manager.cpp).

## Model and edge edits

Bind the manager to the map's yield rules. For new maps, call `Reset` before appending rivers. This clears the roster and both plot tables and sets the next ID to 1. The fresh archive value before reset is 0. Adding an explicit ID reuses an existing instance and advances the counter only for a new ID at or above the current counter. The model owns new instances at stable addresses. Tests and loaders can supply borrowed pointers, the next ID and ordered tables. The host must refresh any borrowed plot-yield pointers after changing floodplains and detach them before removing an instance.

A river has an ID, an optional named type, ordered pairs of plot indices, a list of unique endpoints in first-seen order, and a separate floodplain list. Manager edge edits update the per-plot ID lists after changing the instance. These lists use map-sized vectors for the logical contents of XP2's sparse tables. Edge membership requires both endpoints to carry the ID before scanning the pairs in either order. A missing endpoint can therefore allow repeated pairs. Removing a pair erases the first match and drops the ID from each endpoint no longer in use. Removing a river leaves the floodplain ID table alone. Edge edits do not update the [terrain](terrain.md) crossing masks.

## Discovery

The host invokes discovery on a plot with a civilization hash and the gameplay stream. For each plot ID, skip absent instances and keep any existing name if the discovering civilization is also set. Otherwise store the civilization before choosing the type. Newly assigned types affect later choices immediately.

The first candidate list retains all matching resolved civilization links, including repeats, except names already in use. If that list is empty, scan unused names in definition order and exclude any linked to a different major civilization that was ever alive. One 16-bit bounded draw selects from a nonempty list, including a singleton. An empty list returns −1 without a draw. The name queries accept localized definition text and a supplied two-name formatter. A named floodplain uses its definition name directly.

## Floodplains and prevention

Supply feature hashes with floodplain definitions, the terrain builder for the same map, event definitions in collection order, configured realism and game length. Generation selects the first qualifying run in forward or reverse plot order. Reaching the maximum accepts immediately. A gap or the end requires the minimum. Each accepted plot is rechecked before setting its feature. Generation appends to both the instance list and the per-plot floodplain ID table. Repeating it can add duplicate entries.

World-builder restoration scans in reverse and accepts one consecutive gap. On the second gap it keeps a run of at least three and otherwise clears the run. A short run at the end survives. Restoration replaces the instance list, caps it at 32 plots and appends claims to the existing per-plot table.

Both paths recompute periods even for rivers with no floodplains. For each flood event, extend the severity arrays with Q8 values of −1 turn and zero chance. Only positive frequencies overwrite existing entries. Divide expected turns by frequency and then 100 by the stored period with signed Q8 truncation at each division. The combined plot query recomputes chances from all periods at or above the requested severity, including negative placeholders. It returns −1 in Q8 if the total is nonpositive.

Supply resolved XP2 district and building rows in collection order. The first valid flood-preventing district definition takes precedence when a completed, intact district lies on the river. The wonder lookup requires a completed wonder and an intact district even when the boolean argument is false. Both checks filter on plot owner and report the district owner, which defaults to the plot owner. The existing resolved-owner inputs remain available when the corresponding row list is empty.

## Evidence and limits

The supplied Linux research in `c6-re/tools/linux/map_state_audit.py` identifies the ordered plot arrays, histories, Q8 fields and reverse tables. The flood caller is recorded in `c6-re/evidence/linux/river-flood-dependency-source-1.json`. Control flow and overloads come from build 15296837 of `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The float conversion and signed division are visible at `0x1fceb70` and `0x1fe55e0`. Tests use synthetic maps, definitions and fixed RNG states. No engine comparison was run.

The host supplies resolved rule joins, visibility and any reporting subscribers. Archive tracking and serialization remain outside this implementation. Provide valid plot references for terrain and district queries, nonnegative insertion positions and severities, and finite frequencies representable by the game. Tests cover a tiny positive frequency that truncates to zero. The simulator throws on division by zero instead of reproducing a native arithmetic fault.
