#pragma once

#include "xp2/types.hpp"
#include "GameCore/CityGrowth/Reflection/Variants1.hpp"

namespace GameCore::Cache::City {

class Growth {
public:
    class Values {
    public:
        Values();
        // XP2 declaration 0x271a200
        Growth::Values & operator=(const Growth::Values &);
        GameCore::CityGrowth::Reflection::Variants1 m_kVariants;  // 0x0
    };

    Growth(GameCore::Cache::City::Instance * pkParent);
    // XP2 declaration 0x2719af0
    void Initialize(const GameCore::City::Growth * pkCityGrowth, bool bInitailizeChildObjects);
    // XP2 declaration 0x2719b00
    // DWARF: static void Fill(const GameCore::City::Growth * pkCityGrowth, GameCore::Cache::City::Growth::Values & kValues);
    static void Fill(const GameCore::City::Growth * pkCityGrowth, Values & kValues);
    // XP2 declaration 0x2719e70
    void Update(const GameCore::City::Growth * pkCityGrowth, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2719ea0
    // DWARF: static void Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues);
    static void Check(const GameCore::City::Growth * pkCityGrowth, const Values & kValues);
    // XP2 declaration 0x2719ed0
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    int GetTurnsUntilGrowth() const;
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
    int GetHousing() const;
    int GetHousingFromWater() const;
    int GetHousingFromBuildings() const;
    int GetHousingFromImprovements() const;
    int GetHousingFromDistricts() const;
    int GetHousingFromCivics() const;
    int GetHousingFromGreatPeople() const;
    int GetHousingFromStartingEra() const;
    int GetHousingFromGreatWorks() const;
    int GetAmenitiesNeeded() const;
    int GetAmenities() const;
    int GetAmenitiesFromLuxuries() const;
    int GetAmenitiesFromEntertainment() const;
    int GetAmenitiesFromCivics() const;
    int GetAmenitiesFromGreatPeople() const;
    int GetAmenitiesFromCityStates() const;
    int GetAmenitiesFromReligion() const;
    int GetAmenitiesFromNationalParks() const;
    int GetAmenitiesFromStartingEra() const;
    int GetAmenitiesFromImprovements() const;
    int GetAmenitiesLostFromWarWeariness() const;
    int GetAmenitiesLostFromBankruptcy() const;
    int GetAmenitiesFromGovernors() const;
    int GetAmenitiesFromDistricts() const;
    int GetAmenitiesFromNaturalWonders() const;
    int GetAmenitiesFromTraits() const;
    GameCore::HappinessTypes GetHappiness() const;
    // XP2 declaration 0x271a1b0
    GameCore::FixedPoint GetHappinessNonFoodYieldModifier() const;
    // XP2 declaration 0x271a1d0
    GameCore::FixedPoint GetFood() const;
    int GetGrowthThreshold() const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};


} // namespace GameCore::Cache::City
