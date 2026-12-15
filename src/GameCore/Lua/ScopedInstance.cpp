#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d48270
void PushScopedInstanceTypeName(lua_State* L, int index) {
    if (lua_type(L, index) == detail::table)
        lua_getfield(L, index, "TypeName");
    else
        lua_pushnil(L);
}

// Linux XP2 RVA 0x2d482b0
bool CheckScopedInstanceType(lua_State* L, int index, const char* type) {
    PushScopedInstanceTypeName(L, index);
    const bool match = lua_isstring(L, -1) && std::strcmp(lua_tolstring(L, -1, nullptr), type) == 0;
    lua_settop(L, -2);
    return match;
}

} // namespace GameCore::Lua
