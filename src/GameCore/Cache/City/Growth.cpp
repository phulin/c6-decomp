#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2719ae0
Growth::Growth(GameCore::Cache::City::Instance * pkParent) : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2719af0
void Growth::Initialize(const GameCore::City::Growth * pkCityGrowth, bool,
    const Simulation::Economic& economic) {
    Fill(pkCityGrowth, m_kValues, economic);
}

// Linux XP2 RVA 0x2719b00
void Growth::Fill(const GameCore::City::Growth * pkCityGrowth, GameCore::Cache::City::Growth::Values & kValues,
    const Simulation::Economic& economic) {
    const auto& record = pkCityGrowth->GetCity();
    const auto& city = record.city;
    const auto& sources = pkCityGrowth->sources;
    const auto& housing = sources.housing;
    const auto& amenities = sources.amenities;
    using Live = GameCore::City::Growth;
    const auto food = record.yields ? record.yields->GetYield(record.yields->rules.defs.types.food)
                                    : city.GetFoodYield(sources, record.GetCitizens());
    const Simulation::GrowthInputs inputs{food, Live::GetHousing(sources), Live::GetAmenities(sources, economic),
                                  record.GetCulturalIdentity().GetLoyalty()};

    auto& v = kValues.m_kVariants;
    v.m_iTurnsUntilGrowth = Live::GetTurnsUntilGrowth(city, inputs, economic);
    v.m_iTurnsUntilStarvation = Live::GetTurnsUntilStarvation(city, inputs.food_yield_q8, economic);
    v.m_xFoodSurplus.raw = Live::GetFoodSurplus(city, inputs.food_yield_q8, economic);
    v.m_xHousingGrowthModifier.raw = Live::GetHousingGrowthModifier(city, inputs.housing, economic);
    v.m_xHappinessGrowthModifier.raw = Live::GetHappinessGrowthModifier(city, inputs.amenities, economic);
    v.m_xOtherGrowthModifier.raw = Live::GetOtherGrowthModifier(inputs, pkCityGrowth->other_growth_q8);
    v.m_xOccupationGrowthModifier.raw = Live::GetOccupationGrowthModifier();
    v.m_xLoyaltyGrowthModifier.raw = Live::GetLoyaltyGrowthModifier(inputs.loyalty_q8);
    v.m_xOverallGrowthModifier.raw = Live::GetOverallGrowthModifier(city, inputs, economic);
    v.m_iHousing = inputs.housing;
    v.m_iHousingFromWater = Live::GetHousingFromWater(housing);
    v.m_iHousingFromBuildings = Live::GetHousingFromBuildings(sources);
    v.m_iHousingFromImprovements = Live::GetHousingFromImprovements(housing);
    v.m_iHousingFromDistricts = Live::GetHousingFromDistricts(housing);
    v.m_iHousingFromCivics = housing.GetHousingFromCivics();
    v.m_iHousingFromGreatPeople = housing.GetHousingFromGreatPeople();
    v.m_iHousingFromStartingEra = housing.GetHousingFromStartingEra();
    v.m_iHousingFromGreatWorks = housing.GetHousingFromGreatWorks();
    v.m_iAmenitiesNeeded = economic.GetAmenitiesNeeded(city.GetPopulation());
    v.m_iAmenities = inputs.amenities;
    v.m_iAmenitiesFromLuxuries = Live::GetAmenitiesFromLuxuries(amenities);
    v.m_iAmenitiesFromEntertainment = static_cast<int>(static_cast<unsigned>(Live::GetAmenitiesFromEntertainment(sources))
                                                     + amenities.GetAmenitiesFromEntertainmentModified());
    v.m_iAmenitiesFromCivics = amenities.GetAmenitiesFromCivics();
    v.m_iAmenitiesFromGreatPeople = amenities.GetAmenitiesFromGreatPeople();
    v.m_iAmenitiesFromCityStates = amenities.GetAmenitiesFromCityStates();
    v.m_iAmenitiesFromReligion = Live::GetAmenitiesFromReligion(amenities);
    v.m_iAmenitiesFromStartingEra = amenities.GetAmenitiesFromStartingEra();
    v.m_iAmenitiesFromImprovements = amenities.GetAmenitiesFromImprovements();
    v.m_iAmenitiesFromNationalParks = amenities.GetAmenitiesFromNationalParks();
    v.m_iAmenitiesLostFromWarWeariness = Live::GetAmenitiesLostFromWarWeariness(amenities);
    const auto* owner = record.districts.world ? record.districts.GetPlayer() : nullptr;
    const auto* treasury = owner ? owner->GetTreasury() : amenities.treasury;
    v.m_iAmenitiesLostFromBankruptcy = treasury ? treasury->GetBankruptcyAmenities() : amenities.bankruptcy;
    v.m_iAmenitiesFromGovernors = amenities.GetAmenitiesFromGovernors();
    v.m_iAmenitiesFromDistricts = amenities.GetAmenitiesFromDistricts();
    v.m_iAmenitiesFromNaturalWonders = amenities.GetAmenitiesFromNaturalWonders();
    v.m_iAmenitiesFromTraits = amenities.GetAmenitiesFromTraits();
    const auto happiness = Live::GetHappiness(city, inputs.amenities, economic);
    v.m_eHappiness = static_cast<HappinessTypes>(happiness);
    // XP2 overwrites this one slot for every non-food definition in order.
    if (record.yields) {
        const auto& rates = *record.yields;
        const auto& defs = rates.rules.defs;
        for (int i = 0; i < static_cast<int>(defs.yields.size()); ++i) {
            if (i != defs.types.food)
                v.m_xHappinessNonFoodYieldModifier.raw = rates.GetHappinessNonFoodYieldModifier(happiness, i);
        }
    }
    v.m_xFood.raw = pkCityGrowth->GetFood();
    v.m_iGrowthThreshold = economic.GetGrowthThreshold(city.GetPopulation());
}

// Linux XP2 RVA 0x2719e70
void Growth::Update(const GameCore::City::Growth * pkCityGrowth, bool, bool bSyncCheck,
    const Simulation::Economic& economic) {
    if (bSyncCheck) Check(pkCityGrowth, m_kValues, economic);
    Fill(pkCityGrowth, m_kValues, economic);
}

// Linux XP2 RVA 0x2719ea0
void Growth::Check(const GameCore::City::Growth * pkCityGrowth, const GameCore::Cache::City::Growth::Values &,
    const Simulation::Economic& economic) {
    Values scratch;
    Fill(pkCityGrowth, scratch, economic);
}

// Linux XP2 RVA 0x2719ed0
void Growth::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kGrowth.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kGrowth.m_kValues;
}

// Linux XP2 RVA 0x2719ef0
GameCore::Cache::City::Instance * Growth::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x2719f00
int Growth::GetTurnsUntilGrowth() const {
    return m_kValues.m_kVariants.m_iTurnsUntilGrowth;
}

// Linux XP2 RVA 0x2719f10
int Growth::GetTurnsUntilStarvation() const {
    return m_kValues.m_kVariants.m_iTurnsUntilStarvation;
}

// Linux XP2 RVA 0x2719f20
FixedPointT<8> Growth::GetFoodSurplus() const {
    return m_kValues.m_kVariants.m_xFoodSurplus;
}

// Linux XP2 RVA 0x2719f40
FixedPointT<8> Growth::GetHousingGrowthModifier() const {
    return m_kValues.m_kVariants.m_xHousingGrowthModifier;
}

// Linux XP2 RVA 0x2719f60
FixedPointT<8> Growth::GetHappinessGrowthModifier() const {
    return m_kValues.m_kVariants.m_xHappinessGrowthModifier;
}

// Linux XP2 RVA 0x2719f80
FixedPointT<8> Growth::GetOtherGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOtherGrowthModifier;
}

// Linux XP2 RVA 0x2719fa0
FixedPointT<8> Growth::GetOccupationGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOccupationGrowthModifier;
}

// Linux XP2 RVA 0x2719fc0
FixedPointT<8> Growth::GetLoyaltyGrowthModifier() const {
    return m_kValues.m_kVariants.m_xLoyaltyGrowthModifier;
}

// Linux XP2 RVA 0x2719fe0
FixedPointT<8> Growth::GetOverallGrowthModifier() const {
    return m_kValues.m_kVariants.m_xOverallGrowthModifier;
}

// Linux XP2 RVA 0x271a000
int Growth::GetHousing() const {
    return m_kValues.m_kVariants.m_iHousing;
}

// Linux XP2 RVA 0x271a010
int Growth::GetHousingFromWater() const {
    return m_kValues.m_kVariants.m_iHousingFromWater;
}

// Linux XP2 RVA 0x271a020
int Growth::GetHousingFromBuildings() const {
    return m_kValues.m_kVariants.m_iHousingFromBuildings;
}

// Linux XP2 RVA 0x271a030
int Growth::GetHousingFromImprovements() const {
    return m_kValues.m_kVariants.m_iHousingFromImprovements;
}

// Linux XP2 RVA 0x271a040
int Growth::GetHousingFromDistricts() const {
    return m_kValues.m_kVariants.m_iHousingFromDistricts;
}

// Linux XP2 RVA 0x271a050
int Growth::GetHousingFromCivics() const {
    return m_kValues.m_kVariants.m_iHousingFromCivics;
}

// Linux XP2 RVA 0x271a060
int Growth::GetHousingFromGreatPeople() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatPeople;
}

// Linux XP2 RVA 0x271a070
int Growth::GetHousingFromStartingEra() const {
    return m_kValues.m_kVariants.m_iHousingFromStartingEra;
}

// Linux XP2 RVA 0x271a080
int Growth::GetHousingFromGreatWorks() const {
    return m_kValues.m_kVariants.m_iHousingFromGreatWorks;
}

// Linux XP2 RVA 0x271a090
int Growth::GetAmenitiesNeeded() const {
    return m_kValues.m_kVariants.m_iAmenitiesNeeded;
}

// Linux XP2 RVA 0x271a0a0
int Growth::GetAmenities() const {
    return m_kValues.m_kVariants.m_iAmenities;
}

// Linux XP2 RVA 0x271a0b0
int Growth::GetAmenitiesFromLuxuries() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromLuxuries;
}

// Linux XP2 RVA 0x271a0c0
int Growth::GetAmenitiesFromEntertainment() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromEntertainment;
}

// Linux XP2 RVA 0x271a0d0
int Growth::GetAmenitiesFromCivics() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromCivics;
}

// Linux XP2 RVA 0x271a0e0
int Growth::GetAmenitiesFromGreatPeople() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromGreatPeople;
}

// Linux XP2 RVA 0x271a0f0
int Growth::GetAmenitiesFromCityStates() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromCityStates;
}

// Linux XP2 RVA 0x271a100
int Growth::GetAmenitiesFromReligion() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromReligion;
}

// Linux XP2 RVA 0x271a110
int Growth::GetAmenitiesFromNationalParks() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromNationalParks;
}

// Linux XP2 RVA 0x271a120
int Growth::GetAmenitiesFromStartingEra() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromStartingEra;
}

// Linux XP2 RVA 0x271a130
int Growth::GetAmenitiesFromImprovements() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromImprovements;
}

// Linux XP2 RVA 0x271a140
int Growth::GetAmenitiesLostFromWarWeariness() const {
    return m_kValues.m_kVariants.m_iAmenitiesLostFromWarWeariness;
}

// Linux XP2 RVA 0x271a150
int Growth::GetAmenitiesLostFromBankruptcy() const {
    return m_kValues.m_kVariants.m_iAmenitiesLostFromBankruptcy;
}

// Linux XP2 RVA 0x271a160
int Growth::GetAmenitiesFromGovernors() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromGovernors;
}

// Linux XP2 RVA 0x271a170
int Growth::GetAmenitiesFromDistricts() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromDistricts;
}

// Linux XP2 RVA 0x271a180
int Growth::GetAmenitiesFromNaturalWonders() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromNaturalWonders;
}

// Linux XP2 RVA 0x271a190
int Growth::GetAmenitiesFromTraits() const {
    return m_kValues.m_kVariants.m_iAmenitiesFromTraits;
}

// Linux XP2 RVA 0x271a1a0
GameCore::HappinessTypes Growth::GetHappiness() const {
    return m_kValues.m_kVariants.m_eHappiness;
}

// Linux XP2 RVA 0x271a1b0
FixedPointT<8> Growth::GetHappinessNonFoodYieldModifier() const {
    return m_kValues.m_kVariants.m_xHappinessNonFoodYieldModifier;
}

// Linux XP2 RVA 0x271a1d0
FixedPointT<8> Growth::GetFood() const {
    return m_kValues.m_kVariants.m_xFood;
}

// Linux XP2 RVA 0x271a1f0
int Growth::GetGrowthThreshold() const {
    return m_kValues.m_kVariants.m_iGrowthThreshold;
}

// Linux XP2 RVA 0x2718070
Growth::Values::Values() = default;

} // namespace GameCore::Cache::City
