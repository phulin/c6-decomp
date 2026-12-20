#include "GameCore/Lua/API.hpp"

namespace GameCore::Lua::detail {

void pushGlobalTable(lua_State* L, const char* name, int capacity) {
    lua_getglobal(L, name);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, capacity);
        lua_pushvalue(L, -1);
        lua_setglobal(L, name);
    }
}

} // namespace GameCore::Lua::detail
