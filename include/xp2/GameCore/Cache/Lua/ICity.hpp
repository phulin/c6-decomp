#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICity : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICity, GameCore::Cache::City::Instance">> {
public:
    // XP2 declaration 0x2770fc0
    static const char * GetTypeName();
    // XP2 declaration 0x2770fd0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771040
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771050
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2771670
    // DWARF: static int32 lGetLocation(lua_State * L);
    static int32_t lGetLocation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27716b0
    // DWARF: static int32 lGetName(lua_State * L);
    static int32_t lGetName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27716e0
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27717a0
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27717f0
    // DWARF: static int32 lGetBuildings(lua_State * L);
    static int32_t lGetBuildings(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771820
    // DWARF: static int32 lGetBuildQueue(lua_State * L);
    static int32_t lGetBuildQueue(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771850
    // DWARF: static int32 lGetCitizens(lua_State * L);
    static int32_t lGetCitizens(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771880
    // DWARF: static int32 lGetDistricts(lua_State * L);
    static int32_t lGetDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27718b0
    // DWARF: static int32 lGetGold(lua_State * L);
    static int32_t lGetGold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27718e0
    // DWARF: static int32 lGetGrowth(lua_State * L);
    static int32_t lGetGrowth(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771910
    // DWARF: static int32 lGetCulture(lua_State * L);
    static int32_t lGetCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771940
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771970
    // DWARF: static int32 lGetTrade(lua_State * L);
    static int32_t lGetTrade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27719a0
    // DWARF: static int32 lGetCityAI(lua_State * L);
    static int32_t lGetCityAI(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27719d0
    // DWARF: static int32 lGetLastTransferType(lua_State * L);
    static int32_t lGetLastTransferType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771a00
    // DWARF: static int32 lGetYield(lua_State * L);
    static int32_t lGetYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771a60
    // DWARF: static int32 lGetYieldToolTip(lua_State * L);
    static int32_t lGetYieldToolTip(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771ae0
    // DWARF: static int32 lGetBuildingYield(lua_State * L);
    static int32_t lGetBuildingYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771b70
    // DWARF: static int32 lGetBuildingPotentialYield(lua_State * L);
    static int32_t lGetBuildingPotentialYield(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771c10
    // DWARF: static int32 lGetAmenityAdvice(lua_State * L);
    static int32_t lGetAmenityAdvice(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771c80
    // DWARF: static int32 lGetHousingAdvice(lua_State * L);
    static int32_t lGetHousingAdvice(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771cf0
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2771d30
    ICity();
protected:
    // XP2 declaration 0x2771d50
    // DWARF: static int32 lGetX(lua_State * L);
    static int32_t lGetX(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771d60
    // DWARF: static int32 lGetY(lua_State * L);
    static int32_t lGetY(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771d70
    // DWARF: static int32 lGetID(lua_State * L);
    static int32_t lGetID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771d80
    // DWARF: static int32 lGetDistrictID(lua_State * L);
    static int32_t lGetDistrictID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771d90
    // DWARF: static int32 lGetOwner(lua_State * L);
    static int32_t lGetOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771da0
    // DWARF: static int32 lGetOriginalOwner(lua_State * L);
    static int32_t lGetOriginalOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771db0
    // DWARF: static int32 lGetOwnerBeforeOccupation(lua_State * L);
    static int32_t lGetOwnerBeforeOccupation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771dc0
    // DWARF: static int32 lGetPopulation(lua_State * L);
    static int32_t lGetPopulation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771dd0
    // DWARF: static int32 lIsCapital(lua_State * L);
    static int32_t lIsCapital(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771de0
    // DWARF: static int32 lIsOriginalCapital(lua_State * L);
    static int32_t lIsOriginalCapital(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771df0
    // DWARF: static int32 lIsOccupied(lua_State * L);
    static int32_t lIsOccupied(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771e00
    // DWARF: static int32 lCanRaze(lua_State * L);
    static int32_t lCanRaze(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2771e10
    // DWARF: static int32 lGetJustConqueredFrom(lua_State * L);
    static int32_t lGetJustConqueredFrom(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
