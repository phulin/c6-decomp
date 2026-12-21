#include "GameCore/Lua/IEnums.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cac3a0
void IEnums::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2cb1500
void IEnums::EnumStart(lua_State* L, const char* enumType) {
    lua_getglobal(L, enumType);
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 0);
        lua_pushvalue(L, -1);
        lua_setglobal(L, enumType);
    }
}

// Linux XP2 RVA 0x2cb1560
void IEnums::pRegisterEnum(lua_State* L, const char* enumName, const int enumVal) {
    lua_pushinteger(L, enumVal);
    lua_setfield(L, -2, enumName);
}

} // namespace GameCore::Lua
