#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class ICityGrowth : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::ICityGrowth, GameCore::Cache::City::Growth">> {
public:
    // XP2 declaration 0x2773e70
    static const char * GetTypeName();
    // XP2 declaration 0x277b060
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b0d0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b0e0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x277b780
    // DWARF: static int32 lGetCity(lua_State * L);
    static int32_t lGetCity(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x277b7b0
    ICityGrowth();
protected:
    // XP2 declaration 0x277b7d0
    // DWARF: static int32 lGetTurnsUntilGrowth(lua_State * L);
    static int32_t lGetTurnsUntilGrowth(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b7e0
    // DWARF: static int32 lGetTurnsUntilStarvation(lua_State * L);
    static int32_t lGetTurnsUntilStarvation(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b7f0
    // DWARF: static int32 lGetFoodSurplus(lua_State * L);
    static int32_t lGetFoodSurplus(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b800
    // DWARF: static int32 lGetHousingGrowthModifier(lua_State * L);
    static int32_t lGetHousingGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b810
    // DWARF: static int32 lGetHappinessGrowthModifier(lua_State * L);
    static int32_t lGetHappinessGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b820
    // DWARF: static int32 lGetOtherGrowthModifier(lua_State * L);
    static int32_t lGetOtherGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b830
    // DWARF: static int32 lGetOccupationGrowthModifier(lua_State * L);
    static int32_t lGetOccupationGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b840
    // DWARF: static int32 lGetOverallGrowthModifier(lua_State * L);
    static int32_t lGetOverallGrowthModifier(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b850
    // DWARF: static int32 lGetHousing(lua_State * L);
    static int32_t lGetHousing(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b860
    // DWARF: static int32 lGetHousingFromWater(lua_State * L);
    static int32_t lGetHousingFromWater(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b870
    // DWARF: static int32 lGetHousingFromBuildings(lua_State * L);
    static int32_t lGetHousingFromBuildings(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b880
    // DWARF: static int32 lGetHousingFromImprovements(lua_State * L);
    static int32_t lGetHousingFromImprovements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b890
    // DWARF: static int32 lGetHousingFromDistricts(lua_State * L);
    static int32_t lGetHousingFromDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8a0
    // DWARF: static int32 lGetHousingFromCivics(lua_State * L);
    static int32_t lGetHousingFromCivics(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8b0
    // DWARF: static int32 lGetHousingFromGreatPeople(lua_State * L);
    static int32_t lGetHousingFromGreatPeople(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8c0
    // DWARF: static int32 lGetHousingFromStartingEra(lua_State * L);
    static int32_t lGetHousingFromStartingEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8d0
    // DWARF: static int32 lGetHousingFromGreatWorks(lua_State * L);
    static int32_t lGetHousingFromGreatWorks(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8e0
    // DWARF: static int32 lGetFood(lua_State * L);
    static int32_t lGetFood(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b8f0
    // DWARF: static int32 lGetGrowthThreshold(lua_State * L);
    static int32_t lGetGrowthThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b900
    // DWARF: static int32 lGetAmenitiesNeeded(lua_State * L);
    static int32_t lGetAmenitiesNeeded(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b910
    // DWARF: static int32 lGetAmenities(lua_State * L);
    static int32_t lGetAmenities(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b920
    // DWARF: static int32 lGetAmenitiesFromLuxuries(lua_State * L);
    static int32_t lGetAmenitiesFromLuxuries(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b930
    // DWARF: static int32 lGetAmenitiesFromEntertainment(lua_State * L);
    static int32_t lGetAmenitiesFromEntertainment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b940
    // DWARF: static int32 lGetAmenitiesFromCivics(lua_State * L);
    static int32_t lGetAmenitiesFromCivics(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b950
    // DWARF: static int32 lGetAmenitiesFromGreatPeople(lua_State * L);
    static int32_t lGetAmenitiesFromGreatPeople(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b960
    // DWARF: static int32 lGetAmenitiesFromCityStates(lua_State * L);
    static int32_t lGetAmenitiesFromCityStates(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b970
    // DWARF: static int32 lGetAmenitiesFromReligion(lua_State * L);
    static int32_t lGetAmenitiesFromReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b980
    // DWARF: static int32 lGetAmenitiesFromNationalParks(lua_State * L);
    static int32_t lGetAmenitiesFromNationalParks(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b990
    // DWARF: static int32 lGetAmenitiesFromStartingEra(lua_State * L);
    static int32_t lGetAmenitiesFromStartingEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9a0
    // DWARF: static int32 lGetAmenitiesFromImprovements(lua_State * L);
    static int32_t lGetAmenitiesFromImprovements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9b0
    // DWARF: static int32 lGetAmenitiesLostFromWarWeariness(lua_State * L);
    static int32_t lGetAmenitiesLostFromWarWeariness(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9c0
    // DWARF: static int32 lGetAmenitiesLostFromBankruptcy(lua_State * L);
    static int32_t lGetAmenitiesLostFromBankruptcy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9d0
    // DWARF: static int32 lGetAmenitiesFromDistricts(lua_State * L);
    static int32_t lGetAmenitiesFromDistricts(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9e0
    // DWARF: static int32 lGetAmenitiesFromNaturalWonders(lua_State * L);
    static int32_t lGetAmenitiesFromNaturalWonders(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277b9f0
    // DWARF: static int32 lGetAmenitiesFromTraits(lua_State * L);
    static int32_t lGetAmenitiesFromTraits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ba00
    // DWARF: static int32 lGetHappiness(lua_State * L);
    static int32_t lGetHappiness(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x277ba10
    // DWARF: static int32 lGetHappinessNonFoodYieldModifier(lua_State * L);
    static int32_t lGetHappinessNonFoodYieldModifier(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
