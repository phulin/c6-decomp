#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityGrowth.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x277b060
void ICityGrowth::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityGrowth.cpp"),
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

// Linux XP2 RVA 0x277b0d0
void ICityGrowth::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
