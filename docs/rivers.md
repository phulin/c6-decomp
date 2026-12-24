# Rivers and floodplains

## Model and edge edits

A river has an ID, an optional named type, ordered pairs of plot indices, a list of unique endpoints in first-seen order, and a separate floodplain list. Manager edge edits update the per-plot ID lists after changing the instance. These lists use map-sized vectors for the logical contents of XP2's sparse tables. Edge membership requires both endpoints to carry the ID before scanning the pairs in either order. A missing endpoint can therefore allow repeated pairs. Removing a pair erases the first match and drops the ID from each endpoint no longer in use. Removing a river leaves the floodplain ID table alone. Edge edits do not update the [terrain](terrain.md) crossing masks.

## Discovery

For each plot ID, skip absent instances and keep any existing name if the discovering civilization is also set. Otherwise store the civilization before choosing the type. Newly assigned types affect later choices immediately.

The first candidate list retains all matching resolved civilization links, including repeats, except names already in use. If that list is empty, scan unused names in definition order and exclude any linked to a different major civilization that was ever alive. One 16-bit bounded draw selects from a nonempty list, including a singleton. An empty list returns −1 without a draw. A named floodplain uses its definition name directly.

## Floodplains and prevention

World-builder restoration scans in reverse and accepts one consecutive gap. On the second gap it keeps a run of at least three and otherwise clears the run. A short run at the end survives. Restoration replaces the instance list, caps it at 32 plots and appends claims to the existing per-plot table.

Both paths recompute periods even for rivers with no floodplains. For each flood event, extend the severity arrays with Q8 values of −1 turn and zero chance. Only positive frequencies overwrite existing entries. Divide expected turns by frequency and then 100 by the stored period with signed Q8 truncation at each division. The combined plot query recomputes chances from all periods at or above the requested severity, including negative placeholders. It returns −1 in Q8 if the total is nonpositive.

Supply resolved XP2 district and building rows in collection order. The first valid flood-preventing district definition takes precedence when a completed, intact district lies on the river. The wonder lookup requires a completed wonder and an intact district even when the boolean argument is false. Both checks filter on plot owner and report the district owner, which defaults to the plot owner. The existing resolved-owner inputs remain available when the corresponding row list is empty.

## Evidence

The flood caller is recorded in `c6-re/evidence/linux/river-flood-dependency-source-1.json`. Control flow and overloads come from build 15296837 of `libGameCore_XP2.so`, SHA-256 `a0b6611f45ed28fa7bf6e18d608cafddbdd5b1c20cfd880cb50937af731c1faa`. The float conversion and signed division are visible at `0x1fceb70` and `0x1fe55e0`.
