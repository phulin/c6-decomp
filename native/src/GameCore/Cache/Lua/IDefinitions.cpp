#include "GameCore/Cache/Lua/IDefinitions.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27803b0
void IDefinitions::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x27803c0
int IDefinitions::pRegister(lua_State* L) {
    lua_createtable(L, 0, 0);
    lua_pushvalue(L, -1);
    lua_setglobal(L, "Definitions");
    hks_pushnamedcclosure(L, lGetTypeHash, 0, "lGetTypeHash", 0);
    lua_setfield(L, -2, "GetTypeHash");
    hks_pushnamedcclosure(L, lGetTypeName, 0, "lGetTypeName", 0);
    lua_setfield(L, -2, "GetTypeName");
    lua_pop(L, 1);
    return 0;
}

} // namespace GameCore::Cache::Lua
