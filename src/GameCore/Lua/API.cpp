#include "GameCore/Lua/API.hpp"

namespace GameCore::Lua::detail {

void registerProtected(lua_State* L, lua_CFunction callback) {
    if (lua_cpcall(L, callback, nullptr) != 0) {
        const auto* message = lua_tolstring(L, -1, nullptr);
        std::runtime_error error(message ? message : "Lua registration failed");
        lua_settop(L, -2);
        throw error;
    }
}

void setMethod(lua_State* L, int tableIndex, const char* field,
               lua_CFunction callback, int upvalues) {
    lua_pushcclosure(L, callback, upvalues);
    lua_setfield(L, tableIndex, field);
}

void pushGlobalTable(lua_State* L, const char* name, int capacity) {
    lua_getfield(L, globals, name);
    if (lua_type(L, -1) == nil) {
        lua_settop(L, -2);
        lua_createtable(L, 0, capacity);
        lua_pushvalue(L, -1);
        lua_setfield(L, globals, name);
    }
}

} // namespace GameCore::Lua::detail
