# ExecuteGameCore

The shared template covers 23 XP2 Cache_Trade_Manager.cpp sites (line 22)
and 39 Lua_IGameEffects.cpp sites (line 30). The [function records](../../functions/execute_game_core.tsv)
map each address to its caller and closure.

Run `python3 -B tools/execute_game_core.py --image /path/to/libGameCore_XP2.so`
to compare the pinned GNU listings with ELF symbols and DWARF. The ordinary inline
assembly audit checks the parent DWARF declarations, ELF signatures, both
direct calls and every instruction of each wrapper. The three variants
pass closures on the stack (29), in one register (6) or in two registers (27).

At 0x27f93e0, 0x2cba170 and 0x2cba1d0 the utility vtable call at +0x40
precedes the closure. A second Globals::GetEngineUtility lookup and tail
jump at +0x38 follow it. Compare Utility::CallHook at 0x2ce78b0, which
releases a held lock across the hook and reacquires it afterward. The C++
guard releases on exceptions as well. The native listings show normal
return only.

Lua arguments are checked before locking and result tables are built after
release. Five presentation callers retain pending listings. Gameplay Lua trade calls its manager directly.
