#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Lua {

class ICityGrowth : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Lua::ICityGrowth, GameCore::City::Growth">> {
public:
    // XP2 declaration 0x2ca52b0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
    // XP2 declaration 0x2ca5500
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5510
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca5520
    // DWARF: static int32 lGetTurnsUntilGrowth(lua_State * L);
    static int32_t lGetTurnsUntilGrowth(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5530
    // DWARF: static int32 lGetFoodSurplus(lua_State * L);
    static int32_t lGetFoodSurplus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5540
    // DWARF: static int32 lGetHousing(lua_State * L);
    static int32_t lGetHousing(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5550
    // DWARF: static int32 lGetHousingFromWater(lua_State * L);
    static int32_t lGetHousingFromWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5560
    // DWARF: static int32 lGetHousingFromBuildings(lua_State * L);
    static int32_t lGetHousingFromBuildings(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5570
    // DWARF: static int32 lGetHousingFromImprovements(lua_State * L);
    static int32_t lGetHousingFromImprovements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5580
    // DWARF: static int32 lGetHousingFromDistricts(lua_State * L);
    static int32_t lGetHousingFromDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca5590
    // DWARF: static int32 lGetHousingFromCivics(lua_State * L);
    static int32_t lGetHousingFromCivics(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca55a0
    // DWARF: static int32 lGetAmenities(lua_State * L);
    static int32_t lGetAmenities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca55b0
    // DWARF: static int32 lGetAmenitiesFromLuxuries(lua_State * L);
    static int32_t lGetAmenitiesFromLuxuries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca55c0
    // DWARF: static int32 lGetAmenitiesFromEntertainment(lua_State * L);
    static int32_t lGetAmenitiesFromEntertainment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca55d0
    // DWARF: static int32 lGetAmenitiesFromCivics(lua_State * L);
    static int32_t lGetAmenitiesFromCivics(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ca55e0
    // DWARF: static int32 lGetHappiness(lua_State * L);
    static int32_t lGetHappiness(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
