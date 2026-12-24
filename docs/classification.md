# XP2 address classification

The [whole-image comparison](../tools/reconstruction/matching.md) enumerates
each distinct function start in the pinned ELF file. Aliases can give the
same address more than one symbol.

| Scope | Addresses | Selection |
|---|---:|---|
| In scope | 81,027 | XP2 gameplay and the functions needed by those paths |
| Library | 87,540 | Standard library, EASTL and other generic library functions |
| Out of scope | 9,875 | Functions excluded by the scope decisions |
| Total | 178,442 | Distinct function addresses |

[Scope rules](../tools/reconstruction/match_scope.py) combine function
records, the [runtime worklist](runtime_worklist.tsv), [exclusions](runtime_exclusions.tsv)
and [Lua helper evidence](runtime_lua_helpers.tsv). A callback can inherit
its enclosing function's scope. A game-specific specialization can belong
to XP2 even when its template is a library type.

In `target/reconstruction/match/registered.json`, the `scope` field gives
the decision for each address, `reason` explains it and `status` gives the
comparison result. An excluded function can still call an in-scope function.
Use the [graph](graph.md) to inspect callers and virtual targets.
