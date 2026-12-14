#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance> {
public:
    // Linux XP2 RVA 0x2770fc0
    static const char* GetTypeName() { return "CacheCity"; }
    // XP2 declaration 0x2770fd0
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x2771040
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x2771050
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2771670
    static int32_t lGetLocation(lua_State * L);
    // XP2 declaration 0x27716b0
    static int32_t lGetName(lua_State * L);
    // XP2 declaration 0x27716e0
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x27717a0
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x27717f0
    static int32_t lGetBuildings(lua_State * L);
    // XP2 declaration 0x2771820
    static int32_t lGetBuildQueue(lua_State * L);
    // XP2 declaration 0x2771850
    static int32_t lGetCitizens(lua_State * L);
    // XP2 declaration 0x2771880
    static int32_t lGetDistricts(lua_State * L);
    // XP2 declaration 0x27718b0
    static int32_t lGetGold(lua_State * L);
    // XP2 declaration 0x27718e0
    static int32_t lGetGrowth(lua_State * L);
    // XP2 declaration 0x2771910
    static int32_t lGetCulture(lua_State * L);
    // XP2 declaration 0x2771940
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2771970
    static int32_t lGetTrade(lua_State * L);
    // XP2 declaration 0x27719a0
    static int32_t lGetCityAI(lua_State * L);
    // XP2 declaration 0x27719d0
    static int32_t lGetLastTransferType(lua_State * L);
    // XP2 declaration 0x2771a00
    static int32_t lGetYield(lua_State * L);
    // XP2 declaration 0x2771a60
    static int32_t lGetYieldToolTip(lua_State * L);
    // XP2 declaration 0x2771ae0
    static int32_t lGetBuildingYield(lua_State * L);
    // XP2 declaration 0x2771b70
    static int32_t lGetBuildingPotentialYield(lua_State * L);
    // XP2 declaration 0x2771c10
    static int32_t lGetAmenityAdvice(lua_State * L);
    // XP2 declaration 0x2771c80
    static int32_t lGetHousingAdvice(lua_State * L);
    // XP2 declaration 0x2771cf0
    static int32_t lGetComponentID(lua_State * L);
public:
    // XP2 declaration 0x2771d30
    ICity();
protected:
    // XP2 declaration 0x2771d50
    static int32_t lGetX(lua_State * L);
    // XP2 declaration 0x2771d60
    static int32_t lGetY(lua_State * L);
    // XP2 declaration 0x2771d70
    static int32_t lGetID(lua_State * L);
    // XP2 declaration 0x2771d80
    static int32_t lGetDistrictID(lua_State * L);
    // XP2 declaration 0x2771d90
    static int32_t lGetOwner(lua_State * L);
    // XP2 declaration 0x2771da0
    static int32_t lGetOriginalOwner(lua_State * L);
    // XP2 declaration 0x2771db0
    static int32_t lGetOwnerBeforeOccupation(lua_State * L);
    // XP2 declaration 0x2771dc0
    static int32_t lGetPopulation(lua_State * L);
    // XP2 declaration 0x2771dd0
    static int32_t lIsCapital(lua_State * L);
    // XP2 declaration 0x2771de0
    static int32_t lIsOriginalCapital(lua_State * L);
    // XP2 declaration 0x2771df0
    static int32_t lIsOccupied(lua_State * L);
    // XP2 declaration 0x2771e00
    static int32_t lCanRaze(lua_State * L);
    // XP2 declaration 0x2771e10
    static int32_t lGetJustConqueredFrom(lua_State * L);
};

} // namespace GameCore::Cache::Lua
