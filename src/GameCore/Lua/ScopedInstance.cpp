#include "GameCore/Lua/API.hpp"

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
    const bool match = lua_isstring(L, -1) ? Platform::strcmp(lua_tostring(L, -1), type) == 0 : false;
    lua_pop(L, 1);
    return match;
}

} // namespace GameCore::Lua
