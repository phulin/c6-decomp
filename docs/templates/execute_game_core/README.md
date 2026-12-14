# ExecuteGameCore

The shared template covers 23 XP2 Cache_Trade_Manager.cpp sites (line 22)
and 39 Lua_IGameEffects.cpp sites (line 30). The [function records](../../functions/execute_game_core.tsv)
map each address to its caller and closure. The nine IGameSummary instantiations
belong to a separate namespace and are outside this group.

Run `python3 -B tools/execute_game_core.py --image /path/to/libGameCore_XP2.so`
to compare the pinned GNU listings with ELF symbols and DWARF. The optional
image check uses llvm-dwarfdump-18 to compare the concrete type of the
by-value parameter func with the template argument T. The ordinary inline
assembly audit checks the parent DWARF declarations, ELF signatures, both
direct calls and every instruction of each wrapper. The three variants
pass closures on the stack (29), in one register (6) or in two registers (27).

At 0x27f93e0, 0x2cba170 and 0x2cba1d0 the utility vtable call at +0x40
precedes the closure. A second Globals::GetEngineUtility lookup and tail
jump at +0x38 follow it. Compare Utility::CallHook at 0x2ce78b0, which
releases a held lock across the hook and reacquires it afterward.
The utility binding must stay valid during a call. Without a host the
simulator shares one recursive mutex across all instantiations. The C++
guard releases on exceptions as well. The native listings show normal
return only.

The LuaJIT checks exercise real gameplay reads and verify balanced host
acquisition, nesting, by-value dispatch, C++ unwinding and invalid arguments.
Lua arguments are checked before locking and result tables are built after
release. Five presentation callers retain pending listings. Cache trade
borrows a live component registry and uses the simulator's signed Q8 scalars
and vectors. Gameplay Lua trade calls its manager directly. The trade check
compares all 23 cache queries with the manager on synthetic routes and checks
the gameplay RNG draw count. These are computed checks without a live XP2 run.
