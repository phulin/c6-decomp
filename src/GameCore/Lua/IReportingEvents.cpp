#include "GameCore/Lua/IReportingEvents.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3e8e0
void IReportingEvents::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2d3e8f0
int IReportingEvents::pRegister(lua_State* L) {
    lua_getglobal(L, "ReportingEvents");
    if (lua_isnil(L, -1)) {
        lua_pop(L, 1);
        lua_createtable(L, 0, 3);
        lua_pushvalue(L, -1);
        lua_setglobal(L, "ReportingEvents");
    }
    hks_pushnamedcclosure(L, lSend, 0, "lSend", 0);
    lua_setfield(L, -2, "Send");
    hks_pushnamedcclosure(L, lSendLuaEvent, 0, "lSendLuaEvent", 0);
    lua_setfield(L, -2, "SendLuaEvent");
    return 0;
}

} // namespace GameCore::Lua
