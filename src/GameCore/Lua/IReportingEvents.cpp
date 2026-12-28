#include "Data/TypedVariantMap.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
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

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2d3eb60
int32 IReportingEvents::lSendLuaEvent(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        const auto value2 = lua_tostring(L, 1);
        if (value2) {
            if (*value2 != 0) {
                Data::TypedVariantMap typedVariantMap;
                if (value >= 2) {
                    if (lua_istable(L, 2) != 0) GameCore::Lua::Utility::TableToTypedVariantMap(L, 2, &typedVariantMap);
                }
                typedVariantMap.SetVariant(0xdfbb704d, value2);
                GameCore::Reporting::Event::Send(0xac565dea, typedVariantMap);
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
