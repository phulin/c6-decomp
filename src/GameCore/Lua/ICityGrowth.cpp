#include "GameCore/Lua/ICityGrowth.hpp"
#include "GameCore/City/Growth.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/ICityGrowth.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca5500
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ca5510
const char * ICityGrowth::GetTypeName() { return "CityGrowth"; }

template City::Growth* ScopedInstance<ICityGrowth, City::Growth>::GetInstance(lua_State*, int, bool);

// Linux XP2 RVA 0x2ca52b0
void ICityGrowth::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetTurnsUntilGrowth, 0, "lGetTurnsUntilGrowth", 0);
    lua_setfield(L, t, "GetTurnsUntilGrowth");
    hks_pushnamedcclosure(L, lGetFoodSurplus, 0, "lGetFoodSurplus", 0);
    lua_setfield(L, t, "GetFoodSurplus");
    hks_pushnamedcclosure(L, lGetHousing, 0, "lGetHousing", 0);
    lua_setfield(L, t, "GetHousing");
    hks_pushnamedcclosure(L, lGetHousingFromWater, 0, "lGetHousingFromWater", 0);
    lua_setfield(L, t, "GetHousingFromWater");
    hks_pushnamedcclosure(L, lGetHousingFromBuildings, 0, "lGetHousingFromBuildings", 0);
    lua_setfield(L, t, "GetHousingFromBuildings");
    hks_pushnamedcclosure(L, lGetHousingFromImprovements, 0, "lGetHousingFromImprovements", 0);
    lua_setfield(L, t, "GetHousingFromImprovements");
    hks_pushnamedcclosure(L, lGetHousingFromDistricts, 0, "lGetHousingFromDistricts", 0);
    lua_setfield(L, t, "GetHousingFromDistricts");
    hks_pushnamedcclosure(L, lGetHousingFromCivics, 0, "lGetHousingFromCivics", 0);
    lua_setfield(L, t, "GetHousingFromCivics");
    hks_pushnamedcclosure(L, lGetAmenities, 0, "lGetAmenities", 0);
    lua_setfield(L, t, "GetAmenities");
    hks_pushnamedcclosure(L, lGetAmenitiesFromLuxuries, 0, "lGetAmenitiesFromLuxuries", 0);
    lua_setfield(L, t, "GetAmenitiesFromLuxuries");
    hks_pushnamedcclosure(L, lGetAmenitiesFromEntertainment, 0, "lGetAmenitiesFromEntertainment", 0);
    lua_setfield(L, t, "GetAmenitiesFromEntertainment");
    hks_pushnamedcclosure(L, lGetAmenitiesFromCivics, 0, "lGetAmenitiesFromCivics", 0);
    lua_setfield(L, t, "GetAmenitiesFromCivics");
    hks_pushnamedcclosure(L, lGetHappiness, 0, "lGetHappiness", 0);
    lua_setfield(L, t, "GetHappiness");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ca55a0
int32 ICityGrowth::lGetAmenities(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenities);
}

// Linux XP2 RVA 0x2ca55d0
int32 ICityGrowth::lGetAmenitiesFromCivics(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromCivics);
}

// Linux XP2 RVA 0x2ca55c0
int32 ICityGrowth::lGetAmenitiesFromEntertainment(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromEntertainment);
}

// Linux XP2 RVA 0x2ca55b0
int32 ICityGrowth::lGetAmenitiesFromLuxuries(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetAmenitiesFromLuxuries);
}

// Linux XP2 RVA 0x2ca5530
int32 ICityGrowth::lGetFoodSurplus(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetFoodSurplus);
}

// Linux XP2 RVA 0x2ca55e0
int32 ICityGrowth::lGetHappiness(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHappiness);
}

// Linux XP2 RVA 0x2ca5540
int32 ICityGrowth::lGetHousing(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousing);
}

// Linux XP2 RVA 0x2ca5560
int32 ICityGrowth::lGetHousingFromBuildings(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromBuildings);
}

// Linux XP2 RVA 0x2ca5590
int32 ICityGrowth::lGetHousingFromCivics(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromCivics);
}

// Linux XP2 RVA 0x2ca5580
int32 ICityGrowth::lGetHousingFromDistricts(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromDistricts);
}

// Linux XP2 RVA 0x2ca5570
int32 ICityGrowth::lGetHousingFromImprovements(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromImprovements);
}

// Linux XP2 RVA 0x2ca5550
int32 ICityGrowth::lGetHousingFromWater(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetHousingFromWater);
}

// Linux XP2 RVA 0x2ca5520
int32 ICityGrowth::lGetTurnsUntilGrowth(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Growth::GetTurnsUntilGrowth);
}

} // namespace GameCore::Lua
