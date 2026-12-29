#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Growth; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class ICityGrowth : public GameCore::Lua::ScopedInstance<GameCore::Lua::ICityGrowth, GameCore::City::Growth> {
public:
    // XP2 declaration 0x2ca52b0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca5500
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca5510
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca5520
    static int32 lGetTurnsUntilGrowth(lua_State * L);
    // XP2 declaration 0x2ca5530
    static int32 lGetFoodSurplus(lua_State * L);
    // XP2 declaration 0x2ca5540
    static int32 lGetHousing(lua_State * L);
    // XP2 declaration 0x2ca5550
    static int32 lGetHousingFromWater(lua_State * L);
    // XP2 declaration 0x2ca5560
    static int32 lGetHousingFromBuildings(lua_State * L);
    // XP2 declaration 0x2ca5570
    static int32 lGetHousingFromImprovements(lua_State * L);
    // XP2 declaration 0x2ca5580
    static int32 lGetHousingFromDistricts(lua_State * L);
    // XP2 declaration 0x2ca5590
    static int32 lGetHousingFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55a0
    static int32 lGetAmenities(lua_State * L);
    // XP2 declaration 0x2ca55b0
    static int32 lGetAmenitiesFromLuxuries(lua_State * L);
    // XP2 declaration 0x2ca55c0
    static int32 lGetAmenitiesFromEntertainment(lua_State * L);
    // XP2 declaration 0x2ca55d0
    static int32 lGetAmenitiesFromCivics(lua_State * L);
    // XP2 declaration 0x2ca55e0
    static int32 lGetHappiness(lua_State * L);
};

} // namespace GameCore::Lua
