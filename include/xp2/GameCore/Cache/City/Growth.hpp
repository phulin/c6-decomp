#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::City {

class Growth {
public:
    class Values;
    // XP2 declaration 0x2719ae0
    Growth(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2719af0
    void Initialize(const GameCore::City::Growth * pkCityGrowth, bool bInitailizeChildObjects);
    // XP2 declaration 0x2719b00
    // DWARF: static void Fill(const GameCore::City::Growth * pkCityGrowth, GameCore::Cache::City::Growth::Values & kValues);
    static void Fill(const GameCore::City::Growth * pkCityGrowth, xp2::Type<"GameCore::Cache::City::Growth::Values"> & kValues);
    // XP2 declaration 0x2719e70
    void Update(const GameCore::City::Growth * pkCityGrowth, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2719ea0
    // DWARF: static void Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues);
    static void Check(const GameCore::City::Growth * pkCityGrowth, const xp2::Type<"GameCore::Cache::City::Growth::Values"> & kValues);
    // XP2 declaration 0x2719ed0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    // XP2 declaration 0x2719ef0
    GameCore::Cache::City::Instance * GetCity() const;
    // XP2 declaration 0x2719f00
    int GetTurnsUntilGrowth() const;
    // XP2 declaration 0x2719f10
    int GetTurnsUntilStarvation() const;
    // XP2 declaration 0x2719f20
    GameCore::FixedPoint GetFoodSurplus() const;
    // XP2 declaration 0x2719f40
    GameCore::FixedPoint GetHousingGrowthModifier() const;
    // XP2 declaration 0x2719f60
    GameCore::FixedPoint GetHappinessGrowthModifier() const;
    // XP2 declaration 0x2719f80
    GameCore::FixedPoint GetOtherGrowthModifier() const;
    // XP2 declaration 0x2719fa0
    GameCore::FixedPoint GetOccupationGrowthModifier() const;
    // XP2 declaration 0x2719fc0
    GameCore::FixedPoint GetLoyaltyGrowthModifier() const;
    // XP2 declaration 0x2719fe0
    GameCore::FixedPoint GetOverallGrowthModifier() const;
    // XP2 declaration 0x271a000
    int GetHousing() const;
    // XP2 declaration 0x271a010
    int GetHousingFromWater() const;
    // XP2 declaration 0x271a020
    int GetHousingFromBuildings() const;
    // XP2 declaration 0x271a030
    int GetHousingFromImprovements() const;
    // XP2 declaration 0x271a040
    int GetHousingFromDistricts() const;
    // XP2 declaration 0x271a050
    int GetHousingFromCivics() const;
    // XP2 declaration 0x271a060
    int GetHousingFromGreatPeople() const;
    // XP2 declaration 0x271a070
    int GetHousingFromStartingEra() const;
    // XP2 declaration 0x271a080
    int GetHousingFromGreatWorks() const;
    // XP2 declaration 0x271a090
    int GetAmenitiesNeeded() const;
    // XP2 declaration 0x271a0a0
    int GetAmenities() const;
    // XP2 declaration 0x271a0b0
    int GetAmenitiesFromLuxuries() const;
    // XP2 declaration 0x271a0c0
    int GetAmenitiesFromEntertainment() const;
    // XP2 declaration 0x271a0d0
    int GetAmenitiesFromCivics() const;
    // XP2 declaration 0x271a0e0
    int GetAmenitiesFromGreatPeople() const;
    // XP2 declaration 0x271a0f0
    int GetAmenitiesFromCityStates() const;
    // XP2 declaration 0x271a100
    int GetAmenitiesFromReligion() const;
    // XP2 declaration 0x271a110
    int GetAmenitiesFromNationalParks() const;
    // XP2 declaration 0x271a120
    int GetAmenitiesFromStartingEra() const;
    // XP2 declaration 0x271a130
    int GetAmenitiesFromImprovements() const;
    // XP2 declaration 0x271a140
    int GetAmenitiesLostFromWarWeariness() const;
    // XP2 declaration 0x271a150
    int GetAmenitiesLostFromBankruptcy() const;
    // XP2 declaration 0x271a160
    int GetAmenitiesFromGovernors() const;
    // XP2 declaration 0x271a170
    int GetAmenitiesFromDistricts() const;
    // XP2 declaration 0x271a180
    int GetAmenitiesFromNaturalWonders() const;
    // XP2 declaration 0x271a190
    int GetAmenitiesFromTraits() const;
    // XP2 declaration 0x271a1a0
    GameCore::HappinessTypes GetHappiness() const;
    // XP2 declaration 0x271a1b0
    GameCore::FixedPoint GetHappinessNonFoodYieldModifier() const;
    // XP2 declaration 0x271a1d0
    GameCore::FixedPoint GetFood() const;
    // XP2 declaration 0x271a1f0
    int GetGrowthThreshold() const;
private:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    xp2::Type<"GameCore::Cache::City::Growth::Values"> m_kValues;  // 0x8
};

class Growth::Values {
public:
    // XP2 declaration 0x2718070
    Values();
    // XP2 declaration 0x271a200
    Growth::Values & operator=(const Growth::Values &);
private:
    xp2::Type<"GameCore::CityGrowth::Reflection::Variants1"> m_kVariants;  // 0x0
};

} // namespace xp2::GameCore::Cache::City
