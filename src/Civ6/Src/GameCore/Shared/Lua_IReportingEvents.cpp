#include "CivTech/Libs/Lua/Lua_Common.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Lua_IReportingEvents.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"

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

// Linux XP2 RVA 0x2d3e9b0
int32 IReportingEvents::lSend(lua_State * L) {
    int result5;
    int result3;
    int result;
    int result4;
    int result2;
    const auto value = lua_gettop(L);
    if (value > 0) {
        const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
        Data::TypedVariantMap typedVariantMap;
        if (value != 1) {
            int i2 = 1;
            int i3 = 0;
            int i4 = 0;
            while (true) {
                if (lua_istable(L, i2 + 1) != 0) {
                    GameCore::Lua::Utility::TableToTypedVariantMap(L, i2 + 1, &typedVariantMap);
                    if ((i2 + 1) >= value) break;
                    result = i3;
                    result2 = i4;
                } else {
                    if (lua_isnumber(L, i2 + 1) != 0) {
                        if (i4 != 2) {
                            if (i4 != 1) {
                                if (i4 == 0) typedVariantMap.SetVariant(0xd6fcf3e4, lua_tointeger(L, i2 + 1));
                            } else {
                                typedVariantMap.SetVariant(0xa1fbc372, lua_tointeger(L, i2 + 1));
                            }
                        } else {
                            typedVariantMap.SetVariant(0x38f292c8, lua_tointeger(L, i2 + 1));
                        }
                        if ((i2 + 1) >= value) break;
                        result3 = i3;
                        result4 = i4 + 1;
                    } else {
                        if (lua_isstring(L, i2 + 1) != 0) {
                            if (i3 != 1) {
                                if (i3 == 0) typedVariantMap.SetVariant(0xc4d568d1, lua_tostring(L, i2 + 1));
                            } else {
                                typedVariantMap.SetVariant(0xb3d25847, lua_tostring(L, i2 + 1));
                            }
                            if ((i2 + 1) >= value) {
                                GameCore::Reporting::Event::Send(numberOrHash, typedVariantMap);
                                return 0;
                            }
                            result5 = i3 + 1;
                        } else {
                            if ((i2 + 1) >= value) break;
                            result5 = i3;
                        }
                        result3 = result5;
                        result4 = i4;
                    }
                    result = result3;
                    result2 = result4;
                }
                ++i2;
                i3 = result;
                i4 = result2;
            }
        }
        GameCore::Reporting::Event::Send(numberOrHash, typedVariantMap);
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2d3eb60
int32 IReportingEvents::lSendLuaEvent(lua_State * L) {
    const auto value = lua_gettop(L);
    if (value > 0) {
        const auto value2 = lua_tostring(L, 1);
        if (value2 && *value2 != 0) {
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

} // namespace GameCore::Lua
