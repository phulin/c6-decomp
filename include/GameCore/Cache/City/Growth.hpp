#pragma once

#include "XP2/Types.hpp"
#include "GameCore/CityGrowth/Reflection/Variants1.hpp"

namespace Simulation { class Economic; }

namespace GameCore::Cache::City {

class Growth {
public:
    // Implicit special members.
    // Linux XP2 RVA 0x271a200
    class Values {
    public:
        Values();
        GameCore::CityGrowth::Reflection::Variants1 m_kVariants;  // 0x0
    };
    Growth(GameCore::Cache::City::Instance * pkParent);
    void Initialize(const GameCore::City::Growth * pkCityGrowth, bool bInitailizeChildObjects,
        const Simulation::Economic& economic);
    // DWARF: static void Fill(const GameCore::City::Growth * pkCityGrowth, GameCore::Cache::City::Growth::Values & kValues);
    static void Fill(const GameCore::City::Growth * pkCityGrowth, Values & kValues,
        const Simulation::Economic& economic);
    void Update(const GameCore::City::Growth * pkCityGrowth, bool bUpdateChildObjects, bool bSyncCheck,
        const Simulation::Economic& economic);
    // DWARF: static void Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values & kValues);
    static void Check(const GameCore::City::Growth * pkCityGrowth, const Values & kValues,
        const Simulation::Economic& economic);
    void Update(const GameCore::Cache::City::EventStream::Entry & kEventData);
    GameCore::Cache::City::Instance * GetCity() const;
    int GetTurnsUntilGrowth() const;
    int GetTurnsUntilStarvation() const;
    FixedPointT<8> GetFoodSurplus() const;
    FixedPointT<8> GetHousingGrowthModifier() const;
    FixedPointT<8> GetHappinessGrowthModifier() const;
    FixedPointT<8> GetOtherGrowthModifier() const;
    FixedPointT<8> GetOccupationGrowthModifier() const;
    FixedPointT<8> GetLoyaltyGrowthModifier() const;
    FixedPointT<8> GetOverallGrowthModifier() const;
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
    FixedPointT<8> GetHappinessNonFoodYieldModifier() const;
    FixedPointT<8> GetFood() const;
    int GetGrowthThreshold() const;
protected:
    GameCore::Cache::City::Instance * m_pkParent;  // 0x0
    Values m_kValues;  // 0x8
};

} // namespace GameCore::Cache::City
