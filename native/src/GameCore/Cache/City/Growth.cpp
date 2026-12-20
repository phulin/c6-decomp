#include "GameCore/Cache/City/Growth.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2719ae0
Growth::Growth(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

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

// Linux XP2 RVA 0x271a1f0
int Growth::GetGrowthThreshold() const {
    return m_kValues.m_kVariants.m_iGrowthThreshold;
}

} // namespace GameCore::Cache::City
