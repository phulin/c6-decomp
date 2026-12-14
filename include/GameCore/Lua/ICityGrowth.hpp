#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class ICityGrowth : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth> {
public:
    // XP2 declaration 0x2ca52b0
    static void PushMethods(lua_State * L, int t);
    // Linux XP2 RVA 0x2ca5500
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // Linux XP2 RVA 0x2ca5510
    static const char* GetTypeName() { return "CityGrowth"; }
protected:
    // XP2 declaration 0x2ca5520
    static int32_t lGetTurnsUntilGrowth(lua_State * L);
    // XP2 declaration 0x2ca5530
    static int32_t lGetFoodSurplus(lua_State * L);
    // XP2 declaration 0x2ca5540
    static int32_t lGetHousing(lua_State * L);
    // XP2 declaration 0x2ca5550
    static int32_t lGetHousingFromWater(lua_State * L);
    // XP2 declaration 0x2ca5560
    static int32_t lGetHousingFromBuildings(lua_State * L);
    // XP2 declaration 0x2ca5570
    static int32_t lGetHousingFromImprovements(lua_State * L);
    // XP2 declaration 0x2ca5580
    static int32_t lGetHousingFromDistricts(lua_State * L);
    // XP2 declaration 0x2ca5590
    static int32_t lGetHousingFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55a0
    static int32_t lGetAmenities(lua_State * L);
    // XP2 declaration 0x2ca55b0
    static int32_t lGetAmenitiesFromLuxuries(lua_State * L);
    // XP2 declaration 0x2ca55c0
    static int32_t lGetAmenitiesFromEntertainment(lua_State * L);
    // XP2 declaration 0x2ca55d0
    static int32_t lGetAmenitiesFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55e0
    static int32_t lGetHappiness(lua_State * L);
};

} // namespace GameCore::Lua
