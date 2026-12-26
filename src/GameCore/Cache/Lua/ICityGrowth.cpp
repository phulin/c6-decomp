#include "GameCore/Cache/Lua/ICityGrowth.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Growth.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/HappinessTypes.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e70
const char * ICityGrowth::GetTypeName() { return "CacheCityGrowth"; }

// Linux XP2 RVA 0x277b0d0
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x277b060
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.cpp",
            27, 51, 0) ICityGrowth());
    }
}

// Linux XP2 RVA 0x277b0e0
void ICityGrowth::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetTurnsUntilGrowth, 0, "lGetTurnsUntilGrowth", 0);
    lua_setfield(L, t, "GetTurnsUntilGrowth");
    hks_pushnamedcclosure(L, lGetTurnsUntilStarvation, 0, "lGetTurnsUntilStarvation", 0);
    lua_setfield(L, t, "GetTurnsUntilStarvation");
    hks_pushnamedcclosure(L, lGetFoodSurplus, 0, "lGetFoodSurplus", 0);
    lua_setfield(L, t, "GetFoodSurplus");
    hks_pushnamedcclosure(L, lGetHousingGrowthModifier, 0, "lGetHousingGrowthModifier", 0);
    lua_setfield(L, t, "GetHousingGrowthModifier");
    hks_pushnamedcclosure(L, lGetHappinessGrowthModifier, 0, "lGetHappinessGrowthModifier", 0);
    lua_setfield(L, t, "GetHappinessGrowthModifier");
    hks_pushnamedcclosure(L, lGetOtherGrowthModifier, 0, "lGetOtherGrowthModifier", 0);
    lua_setfield(L, t, "GetOtherGrowthModifier");
    hks_pushnamedcclosure(L, lGetOccupationGrowthModifier, 0, "lGetOccupationGrowthModifier", 0);
    lua_setfield(L, t, "GetOccupationGrowthModifier");
    hks_pushnamedcclosure(L, lGetOverallGrowthModifier, 0, "lGetOverallGrowthModifier", 0);
    lua_setfield(L, t, "GetOverallGrowthModifier");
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
    hks_pushnamedcclosure(L, lGetHousingFromGreatPeople, 0, "lGetHousingFromGreatPeople", 0);
    lua_setfield(L, t, "GetHousingFromGreatPeople");
    hks_pushnamedcclosure(L, lGetHousingFromStartingEra, 0, "lGetHousingFromStartingEra", 0);
    lua_setfield(L, t, "GetHousingFromStartingEra");
    hks_pushnamedcclosure(L, lGetHousingFromGreatWorks, 0, "lGetHousingFromGreatWorks", 0);
    lua_setfield(L, t, "GetHousingFromGreatWorks");
    hks_pushnamedcclosure(L, lGetFood, 0, "lGetFood", 0);
    lua_setfield(L, t, "GetFood");
    hks_pushnamedcclosure(L, lGetGrowthThreshold, 0, "lGetGrowthThreshold", 0);
    lua_setfield(L, t, "GetGrowthThreshold");
    hks_pushnamedcclosure(L, lGetAmenitiesNeeded, 0, "lGetAmenitiesNeeded", 0);
    lua_setfield(L, t, "GetAmenitiesNeeded");
    hks_pushnamedcclosure(L, lGetAmenities, 0, "lGetAmenities", 0);
    lua_setfield(L, t, "GetAmenities");
    hks_pushnamedcclosure(L, lGetAmenitiesFromLuxuries, 0, "lGetAmenitiesFromLuxuries", 0);
    lua_setfield(L, t, "GetAmenitiesFromLuxuries");
    hks_pushnamedcclosure(L, lGetAmenitiesFromEntertainment, 0, "lGetAmenitiesFromEntertainment", 0);
    lua_setfield(L, t, "GetAmenitiesFromEntertainment");
    hks_pushnamedcclosure(L, lGetAmenitiesFromCivics, 0, "lGetAmenitiesFromCivics", 0);
    lua_setfield(L, t, "GetAmenitiesFromCivics");
    hks_pushnamedcclosure(L, lGetAmenitiesFromGreatPeople, 0, "lGetAmenitiesFromGreatPeople", 0);
    lua_setfield(L, t, "GetAmenitiesFromGreatPeople");
    hks_pushnamedcclosure(L, lGetAmenitiesFromCityStates, 0, "lGetAmenitiesFromCityStates", 0);
    lua_setfield(L, t, "GetAmenitiesFromCityStates");
    hks_pushnamedcclosure(L, lGetAmenitiesFromReligion, 0, "lGetAmenitiesFromReligion", 0);
    lua_setfield(L, t, "GetAmenitiesFromReligion");
    hks_pushnamedcclosure(L, lGetAmenitiesFromNationalParks, 0, "lGetAmenitiesFromNationalParks", 0);
    lua_setfield(L, t, "GetAmenitiesFromNationalParks");
    hks_pushnamedcclosure(L, lGetAmenitiesFromStartingEra, 0, "lGetAmenitiesFromStartingEra", 0);
    lua_setfield(L, t, "GetAmenitiesFromStartingEra");
    hks_pushnamedcclosure(L, lGetAmenitiesFromImprovements, 0, "lGetAmenitiesFromImprovements", 0);
    lua_setfield(L, t, "GetAmenitiesFromImprovements");
    hks_pushnamedcclosure(L, lGetAmenitiesLostFromWarWeariness, 0, "lGetAmenitiesLostFromWarWeariness", 0);
    lua_setfield(L, t, "GetAmenitiesLostFromWarWeariness");
    hks_pushnamedcclosure(L, lGetAmenitiesLostFromBankruptcy, 0, "lGetAmenitiesLostFromBankruptcy", 0);
    lua_setfield(L, t, "GetAmenitiesLostFromBankruptcy");
    hks_pushnamedcclosure(L, lGetAmenitiesFromDistricts, 0, "lGetAmenitiesFromDistricts", 0);
    lua_setfield(L, t, "GetAmenitiesFromDistricts");
    hks_pushnamedcclosure(L, lGetAmenitiesFromNaturalWonders, 0, "lGetAmenitiesFromNaturalWonders", 0);
    lua_setfield(L, t, "GetAmenitiesFromNaturalWonders");
    hks_pushnamedcclosure(L, lGetAmenitiesFromTraits, 0, "lGetAmenitiesFromTraits", 0);
    lua_setfield(L, t, "GetAmenitiesFromTraits");
    hks_pushnamedcclosure(L, lGetHappiness, 0, "lGetHappiness", 0);
    lua_setfield(L, t, "GetHappiness");
    hks_pushnamedcclosure(L, lGetHappinessNonFoodYieldModifier, 0, "lGetHappinessNonFoodYieldModifier", 0);
    lua_setfield(L, t, "GetHappinessNonFoodYieldModifier");
}

// Linux XP2 RVA 0x277b780
int32 ICityGrowth::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x277b7d0
int32 ICityGrowth::lGetTurnsUntilGrowth(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetTurnsUntilGrowth);
}

// Linux XP2 RVA 0x277b7e0
int32 ICityGrowth::lGetTurnsUntilStarvation(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetTurnsUntilStarvation);
}

// Linux XP2 RVA 0x277b7f0
int32 ICityGrowth::lGetFoodSurplus(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetFoodSurplus);
}

// Linux XP2 RVA 0x277b800
int32 ICityGrowth::lGetHousingGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingGrowthModifier);
}

// Linux XP2 RVA 0x277b810
int32 ICityGrowth::lGetHappinessGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappinessGrowthModifier);
}

// Linux XP2 RVA 0x277b820
int32 ICityGrowth::lGetOtherGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOtherGrowthModifier);
}

// Linux XP2 RVA 0x277b830
int32 ICityGrowth::lGetOccupationGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOccupationGrowthModifier);
}

// Linux XP2 RVA 0x277b840
int32 ICityGrowth::lGetOverallGrowthModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetOverallGrowthModifier);
}

// Linux XP2 RVA 0x277b850
int32 ICityGrowth::lGetHousing(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousing);
}

// Linux XP2 RVA 0x277b860
int32 ICityGrowth::lGetHousingFromWater(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromWater);
}

// Linux XP2 RVA 0x277b870
int32 ICityGrowth::lGetHousingFromBuildings(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromBuildings);
}

// Linux XP2 RVA 0x277b880
int32 ICityGrowth::lGetHousingFromImprovements(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromImprovements);
}

// Linux XP2 RVA 0x277b890
int32 ICityGrowth::lGetHousingFromDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromDistricts);
}

// Linux XP2 RVA 0x277b8a0
int32 ICityGrowth::lGetHousingFromCivics(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromCivics);
}

// Linux XP2 RVA 0x277b8b0
int32 ICityGrowth::lGetHousingFromGreatPeople(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromGreatPeople);
}

// Linux XP2 RVA 0x277b8c0
int32 ICityGrowth::lGetHousingFromStartingEra(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromStartingEra);
}

// Linux XP2 RVA 0x277b8d0
int32 ICityGrowth::lGetHousingFromGreatWorks(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHousingFromGreatWorks);
}

// Linux XP2 RVA 0x277b8e0
int32 ICityGrowth::lGetFood(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetFood);
}

// Linux XP2 RVA 0x277b8f0
int32 ICityGrowth::lGetGrowthThreshold(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetGrowthThreshold);
}

// Linux XP2 RVA 0x277b900
int32 ICityGrowth::lGetAmenitiesNeeded(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesNeeded);
}

// Linux XP2 RVA 0x277b910
int32 ICityGrowth::lGetAmenities(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenities);
}

// Linux XP2 RVA 0x277b920
int32 ICityGrowth::lGetAmenitiesFromLuxuries(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromLuxuries);
}

// Linux XP2 RVA 0x277b930
int32 ICityGrowth::lGetAmenitiesFromEntertainment(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromEntertainment);
}

// Linux XP2 RVA 0x277b940
int32 ICityGrowth::lGetAmenitiesFromCivics(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromCivics);
}

// Linux XP2 RVA 0x277b950
int32 ICityGrowth::lGetAmenitiesFromGreatPeople(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromGreatPeople);
}

// Linux XP2 RVA 0x277b960
int32 ICityGrowth::lGetAmenitiesFromCityStates(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromCityStates);
}

// Linux XP2 RVA 0x277b970
int32 ICityGrowth::lGetAmenitiesFromReligion(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromReligion);
}

// Linux XP2 RVA 0x277b980
int32 ICityGrowth::lGetAmenitiesFromNationalParks(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromNationalParks);
}

// Linux XP2 RVA 0x277b990
int32 ICityGrowth::lGetAmenitiesFromStartingEra(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromStartingEra);
}

// Linux XP2 RVA 0x277b9a0
int32 ICityGrowth::lGetAmenitiesFromImprovements(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromImprovements);
}

// Linux XP2 RVA 0x277b9b0
int32 ICityGrowth::lGetAmenitiesLostFromWarWeariness(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesLostFromWarWeariness);
}

// Linux XP2 RVA 0x277b9c0
int32 ICityGrowth::lGetAmenitiesLostFromBankruptcy(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesLostFromBankruptcy);
}

// Linux XP2 RVA 0x277b9d0
int32 ICityGrowth::lGetAmenitiesFromDistricts(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromDistricts);
}

// Linux XP2 RVA 0x277b9e0
int32 ICityGrowth::lGetAmenitiesFromNaturalWonders(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromNaturalWonders);
}

// Linux XP2 RVA 0x277b9f0
int32 ICityGrowth::lGetAmenitiesFromTraits(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetAmenitiesFromTraits);
}

// Linux XP2 RVA 0x277ba00
int32 ICityGrowth::lGetHappiness(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappiness);
}

// Linux XP2 RVA 0x277ba10
int32 ICityGrowth::lGetHappinessNonFoodYieldModifier(lua_State* L) {
    return BasicLuaMethod(L, &City::Growth::GetHappinessNonFoodYieldModifier);
}

} // namespace GameCore::Cache::Lua
