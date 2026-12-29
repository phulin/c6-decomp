#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::City { class Growth; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class ICityGrowth : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth> {
public:
    // XP2 declaration 0x277b060
    static void Register(lua_State * L);
    // XP2 declaration 0x277b0e0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x277b0d0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2773e70
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x277b780
    static int32 lGetCity(lua_State * L);
    // XP2 declaration 0x277b7d0
    static int32 lGetTurnsUntilGrowth(lua_State * L);
    // XP2 declaration 0x277b7e0
    static int32 lGetTurnsUntilStarvation(lua_State * L);
    // XP2 declaration 0x277b7f0
    static int32 lGetFoodSurplus(lua_State * L);
    // XP2 declaration 0x277b800
    static int32 lGetHousingGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b810
    static int32 lGetHappinessGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b820
    static int32 lGetOtherGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b830
    static int32 lGetOccupationGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b840
    static int32 lGetOverallGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b850
    static int32 lGetHousing(lua_State * L);
    // XP2 declaration 0x277b860
    static int32 lGetHousingFromWater(lua_State * L);
    // XP2 declaration 0x277b870
    static int32 lGetHousingFromBuildings(lua_State * L);
    // XP2 declaration 0x277b880
    static int32 lGetHousingFromImprovements(lua_State * L);
    // XP2 declaration 0x277b890
    static int32 lGetHousingFromDistricts(lua_State * L);
    // XP2 declaration 0x277b8a0
    static int32 lGetHousingFromCivics(lua_State * L);
    // XP2 declaration 0x277b8b0
    static int32 lGetHousingFromGreatPeople(lua_State * L);
    // XP2 declaration 0x277b8c0
    static int32 lGetHousingFromStartingEra(lua_State * L);
    // XP2 declaration 0x277b8d0
    static int32 lGetHousingFromGreatWorks(lua_State * L);
    // XP2 declaration 0x277b8e0
    static int32 lGetFood(lua_State * L);
    // XP2 declaration 0x277b8f0
    static int32 lGetGrowthThreshold(lua_State * L);
    // XP2 declaration 0x277b900
    static int32 lGetAmenitiesNeeded(lua_State * L);
    // XP2 declaration 0x277b910
    static int32 lGetAmenities(lua_State * L);
    // XP2 declaration 0x277b920
    static int32 lGetAmenitiesFromLuxuries(lua_State * L);
    // XP2 declaration 0x277b930
    static int32 lGetAmenitiesFromEntertainment(lua_State * L);
    // XP2 declaration 0x277b940
    static int32 lGetAmenitiesFromCivics(lua_State * L);
    // XP2 declaration 0x277b950
    static int32 lGetAmenitiesFromGreatPeople(lua_State * L);
    // XP2 declaration 0x277b960
    static int32 lGetAmenitiesFromCityStates(lua_State * L);
    // XP2 declaration 0x277b970
    static int32 lGetAmenitiesFromReligion(lua_State * L);
    // XP2 declaration 0x277b980
    static int32 lGetAmenitiesFromNationalParks(lua_State * L);
    // XP2 declaration 0x277b990
    static int32 lGetAmenitiesFromStartingEra(lua_State * L);
    // XP2 declaration 0x277b9a0
    static int32 lGetAmenitiesFromImprovements(lua_State * L);
    // XP2 declaration 0x277b9b0
    static int32 lGetAmenitiesLostFromWarWeariness(lua_State * L);
    // XP2 declaration 0x277b9c0
    static int32 lGetAmenitiesLostFromBankruptcy(lua_State * L);
    // XP2 declaration 0x277b9d0
    static int32 lGetAmenitiesFromDistricts(lua_State * L);
    // XP2 declaration 0x277b9e0
    static int32 lGetAmenitiesFromNaturalWonders(lua_State * L);
    // XP2 declaration 0x277b9f0
    static int32 lGetAmenitiesFromTraits(lua_State * L);
    // XP2 declaration 0x277ba00
    static int32 lGetHappiness(lua_State * L);
    // XP2 declaration 0x277ba10
    static int32 lGetHappinessNonFoodYieldModifier(lua_State * L);
};

} // namespace GameCore::Cache::Lua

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
