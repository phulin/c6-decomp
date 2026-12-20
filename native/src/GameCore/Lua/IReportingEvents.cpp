#include "GameCore/Lua/IReportingEvents.hpp"
#include "GameCore/Lua/API.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3e8e0
void IReportingEvents::Register(lua_State* L) {
    ::Lua::Details::CCallWithErrorHandling(L, pRegister, nullptr);
}

// Linux XP2 RVA 0x2d3e8f0
int IReportingEvents::pRegister(lua_State* L) {
    GameCore::Lua::detail::pushGlobalTable(L, "ReportingEvents", 3);
    hks_pushnamedcclosure(L, lSend, 0, "lSend", 0);
    lua_setfield(L, -2, "Send");
    hks_pushnamedcclosure(L, lSendLuaEvent, 0, "lSendLuaEvent", 0);
    lua_setfield(L, -2, "SendLuaEvent");
    return 0;
}

} // namespace GameCore::Lua
