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
