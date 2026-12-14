#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Lua::ICity, GameCore::City::Instance> {
public:
    // Linux XP2 RVA 0x2ca12e0
    static const char* GetTypeName() { return "City"; }
    // XP2 declaration 0x2ca13f0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2ca1460
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2ca1470
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ca1930
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2ca1970
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x2ca19b0
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x2ca19f0
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x2ca1a20
    static int32_t lGetPlot(lua_State * L);
    // XP2 declaration 0x2ca1a60
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x2ca1aa0
    static int32_t lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2ca1ae0
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x2ca1b30
    static int32_t lGetBuildings(lua_State * L);
    // XP2 declaration 0x2ca1b60
    static int32_t lGetCitizens(lua_State * L);
    // XP2 declaration 0x2ca1b90
    static int32_t lGetGrowth(lua_State * L);
    // XP2 declaration 0x2ca1bc0
    static int32_t lGetBuildQueue(lua_State * L);
    // XP2 declaration 0x2ca1bf0
    static int32_t lGetDistricts(lua_State * L);
    // XP2 declaration 0x2ca1c20
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2ca1c50
    static int32_t lGetOwnedPlots(lua_State * L);
    // XP2 declaration 0x2ca1d30
    static int32_t lGetBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1d80
    static int32_t lSetBuildingFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1de0
    static int32_t lGetUnitFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1e30
    static int32_t lSetUnitFaithPurchaseEnabled(lua_State * L);
    // XP2 declaration 0x2ca1e90
    static int32_t lGetYield(lua_State * L);
    // XP2 declaration 0x2ca1ef0
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2ca1f20
    static int32_t lSetProperty(lua_State * L);
    // XP2 declaration 0x2ca1fa0
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x2ca1ff0
    static int32_t lAttachModifierByID(lua_State * L);
public:
    // XP2 declaration 0x2ca2130
    ICity();
protected:
    // XP2 declaration 0x2ca2150
    static int32_t lGetPopulation(lua_State * L);
    // XP2 declaration 0x2ca2160
    static int32_t lChangePopulation(lua_State * L);
    // XP2 declaration 0x2ca2170
    static int32_t lSetName(lua_State * L);
};

} // namespace GameCore::Lua
