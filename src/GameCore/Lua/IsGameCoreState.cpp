#include "GameCore/Scripting/Manager.hpp"

namespace GameCore::Scripting {

// Linux XP2 RVA 0x2d4d1a0
bool Manager::IsGameCoreState(lua_State* L) {
    lua_getfield(L, GameCore::Lua::detail::globals, "GameCoreState");
    const bool found = lua_type(L, -1) != GameCore::Lua::detail::nil;
    lua_settop(L, -2);
    return found;
}

} // namespace GameCore::Scripting
