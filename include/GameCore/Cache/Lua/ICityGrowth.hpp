#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class ICityGrowth : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth> {
public:
    // Linux XP2 RVA 0x2773e70
    static const char* GetTypeName() { return "CacheCityGrowth"; }
    // XP2 declaration 0x277b060
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x277b0d0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x277b0e0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x277b780
    static int32_t lGetCity(lua_State * L);
public:
    // XP2 declaration 0x277b7b0
    ICityGrowth();
protected:
    // XP2 declaration 0x277b7d0
    static int32_t lGetTurnsUntilGrowth(lua_State * L);
    // XP2 declaration 0x277b7e0
    static int32_t lGetTurnsUntilStarvation(lua_State * L);
    // XP2 declaration 0x277b7f0
    static int32_t lGetFoodSurplus(lua_State * L);
    // XP2 declaration 0x277b800
    static int32_t lGetHousingGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b810
    static int32_t lGetHappinessGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b820
    static int32_t lGetOtherGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b830
    static int32_t lGetOccupationGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b840
    static int32_t lGetOverallGrowthModifier(lua_State * L);
    // XP2 declaration 0x277b850
    static int32_t lGetHousing(lua_State * L);
    // XP2 declaration 0x277b860
    static int32_t lGetHousingFromWater(lua_State * L);
    // XP2 declaration 0x277b870
    static int32_t lGetHousingFromBuildings(lua_State * L);
    // XP2 declaration 0x277b880
    static int32_t lGetHousingFromImprovements(lua_State * L);
    // XP2 declaration 0x277b890
    static int32_t lGetHousingFromDistricts(lua_State * L);
    // XP2 declaration 0x277b8a0
    static int32_t lGetHousingFromCivics(lua_State * L);
    // XP2 declaration 0x277b8b0
    static int32_t lGetHousingFromGreatPeople(lua_State * L);
    // XP2 declaration 0x277b8c0
    static int32_t lGetHousingFromStartingEra(lua_State * L);
    // XP2 declaration 0x277b8d0
    static int32_t lGetHousingFromGreatWorks(lua_State * L);
    // XP2 declaration 0x277b8e0
    static int32_t lGetFood(lua_State * L);
    // XP2 declaration 0x277b8f0
    static int32_t lGetGrowthThreshold(lua_State * L);
    // XP2 declaration 0x277b900
    static int32_t lGetAmenitiesNeeded(lua_State * L);
    // XP2 declaration 0x277b910
    static int32_t lGetAmenities(lua_State * L);
    // XP2 declaration 0x277b920
    static int32_t lGetAmenitiesFromLuxuries(lua_State * L);
    // XP2 declaration 0x277b930
    static int32_t lGetAmenitiesFromEntertainment(lua_State * L);
    // XP2 declaration 0x277b940
    static int32_t lGetAmenitiesFromCivics(lua_State * L);
    // XP2 declaration 0x277b950
    static int32_t lGetAmenitiesFromGreatPeople(lua_State * L);
    // XP2 declaration 0x277b960
    static int32_t lGetAmenitiesFromCityStates(lua_State * L);
    // XP2 declaration 0x277b970
    static int32_t lGetAmenitiesFromReligion(lua_State * L);
    // XP2 declaration 0x277b980
    static int32_t lGetAmenitiesFromNationalParks(lua_State * L);
    // XP2 declaration 0x277b990
    static int32_t lGetAmenitiesFromStartingEra(lua_State * L);
    // XP2 declaration 0x277b9a0
    static int32_t lGetAmenitiesFromImprovements(lua_State * L);
    // XP2 declaration 0x277b9b0
    static int32_t lGetAmenitiesLostFromWarWeariness(lua_State * L);
    // XP2 declaration 0x277b9c0
    static int32_t lGetAmenitiesLostFromBankruptcy(lua_State * L);
    // XP2 declaration 0x277b9d0
    static int32_t lGetAmenitiesFromDistricts(lua_State * L);
    // XP2 declaration 0x277b9e0
    static int32_t lGetAmenitiesFromNaturalWonders(lua_State * L);
    // XP2 declaration 0x277b9f0
    static int32_t lGetAmenitiesFromTraits(lua_State * L);
    // XP2 declaration 0x277ba00
    static int32_t lGetHappiness(lua_State * L);
    // XP2 declaration 0x277ba10
    static int32_t lGetHappinessNonFoodYieldModifier(lua_State * L);
};

} // namespace GameCore::Cache::Lua
