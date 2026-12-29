#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * ICityGrowth::GetTypeName() { return "CacheCityGrowth"; }
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromGreatWorks);
}
}
namespace GameCore::Cache::Lua {
inline void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetTurnsUntilGrowth(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetTurnsUntilGrowth);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetTurnsUntilStarvation(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetTurnsUntilStarvation);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetFoodSurplus(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetFoodSurplus);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingGrowthModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHappinessGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappinessGrowthModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetOtherGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOtherGrowthModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetOccupationGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOccupationGrowthModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetOverallGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOverallGrowthModifier);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousing(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousing);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromWater(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromWater);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromBuildings(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromBuildings);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromImprovements(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromImprovements);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromDistricts);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromCivics(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromCivics);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromGreatPeople(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromGreatPeople);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHousingFromStartingEra(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromStartingEra);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetFood(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetFood);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetGrowthThreshold(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetGrowthThreshold);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesNeeded(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesNeeded);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenities(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenities);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromLuxuries(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromLuxuries);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromEntertainment(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromEntertainment);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromCivics(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromCivics);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromGreatPeople(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromGreatPeople);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromCityStates(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromCityStates);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromNationalParks(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromNationalParks);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromStartingEra(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromStartingEra);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromImprovements(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromImprovements);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesLostFromWarWeariness(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesLostFromWarWeariness);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesLostFromBankruptcy(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesLostFromBankruptcy);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromDistricts);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromNaturalWonders(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromNaturalWonders);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetAmenitiesFromTraits(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromTraits);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHappiness(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappiness);
}
}
namespace GameCore::Cache::Lua {
inline int32 ICityGrowth::lGetHappinessNonFoodYieldModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappinessNonFoodYieldModifier);
}
}
