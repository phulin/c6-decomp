#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_CityReligion_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/Cache/City/Religion.cpp.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271f690
void Religion::Fill(const GameCore::City::Religion * pkCityReligion, Values & kValues) {
    kValues.m_kVariants.m_eMajorityReligion = pkCityReligion->GetMajorityReligion();
    kValues.m_kVariants.m_eActivePantheon = pkCityReligion->GetActivePantheon();
    kValues.m_kVariants.m_xPressureFromCity = pkCityReligion->GetPressureFromCity();
    kValues.m_kVariants.m_eNextReligion = pkCityReligion->GetNextReligion();
    kValues.m_kVariants.m_iTurnsToNextReligion = pkCityReligion->GetTurnsToNextReligion();

    kValues.m_vkReligionsInCity.clear();
    for (const auto & row : pkCityReligion->m_ReligionStatus) {
        GameCore::CityReligion::Reflection::ReligionInCity1 value;
        value.m_eReligion = row.m_eReligion;
        value.m_iFollowers = row.m_iFollowers;
        value.m_xPressure = row.m_xPressure;
        kValues.m_vkReligionsInCity.push_back(value);
    }

    kValues.m_vkReligiousPressureSources.clear();
    eastl::vector<GameCore::City::CityReligiousPressure> sources;
    pkCityReligion->GetReligiousPressureBreakdown(sources);
    for (const auto & row : sources) {
        GameCore::CityReligion::Reflection::CityReligiousPressure value;
        value.kCityID = row.kCityID;
        value.eReligionType = row.eReligionType;
        value.xReligiousPressureTotal = row.GetReligiousPressureTotal();
        value.xReligiousPressureFromCity = row.xReligiousPressureFromCity;
        value.xReligiousPressureFromTrade = row.xReligiousPressureFromTrade;
        kValues.m_vkReligiousPressureSources.push_back(value);
    }
}

// Linux XP2 RVA 0x271f670
Religion::Religion(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x271f8e0
void Religion::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kReligion.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kReligion.m_kValues;
}

// Linux XP2 RVA 0x271f900
GameCore::Cache::City::Instance * Religion::GetCity() const {
    return m_pkParent;
}

// Linux XP2 RVA 0x271fa50
GameCore::ReligionTypes Religion::GetNextReligion() const {
    return m_kValues.m_kVariants.m_eNextReligion;
}

// Linux XP2 RVA 0x271fa60
int Religion::GetTurnsToNextReligion() const {
    return m_kValues.m_kVariants.m_iTurnsToNextReligion;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271f680
void Religion::Initialize(const GameCore::City::Religion * pkCityReligion, bool bInitailizeChildObjects) {
    Fill(pkCityReligion, m_kValues);
}

// Linux XP2 RVA 0x271f860
void Religion::Update(const GameCore::City::Religion * pkCityReligion, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityReligion, m_kValues);
    Fill(pkCityReligion, m_kValues);
}

// Linux XP2 RVA 0x271f930
void Religion::GetReligionsInCity(GameCore::Cache::City::Religion::ReligionInCityVector & kReligionsInCity) const {
    kReligionsInCity = m_kValues.m_vkReligionsInCity;
}

// Linux XP2 RVA 0x271f940
GameCore::FixedPoint Religion::GetPressureFromCity() const {
    return m_kValues.m_kVariants.m_xPressureFromCity;
}

// Linux XP2 RVA 0x271fa70
const GameCore::Cache::City::Religion::CityReligiousPressureVector & Religion::GetReligiousPressureSources() const {
    return m_kValues.m_vkReligiousPressureSources;
}

// Linux XP2 RVA 0x271f890
void Religion::Check(const GameCore::City::Religion * pkCityReligion, const GameCore::Cache::City::Religion::Values & kValues) {
    Values scratch;
    Fill(pkCityReligion, scratch);
}

// Linux XP2 RVA 0x271f960
GameCore::FixedPoint Religion::GetTotalPressureOnCity(GameCore::ReligionTypes eReligion) const {
    FixedPoint total(0.0f);
    for (const auto& row : m_kValues.m_vkReligiousPressureSources)
        if (row.eReligionType == eReligion) total += row.xReligiousPressureTotal;
    return total;
}

// Linux XP2 RVA 0x271f9d0
GameCore::FixedPoint Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    FixedPoint total(0.0f);
    for (const auto& row : m_kValues.m_vkReligiousPressureSources)
        if (row.kCityID == kSourceCityID && row.eReligionType == eReligion) total += row.xReligiousPressureTotal;
    return total;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return m_kValues.m_kVariants.m_eActivePantheon;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

GameCore::ReligionTypes Religion::GetMajorityReligion() const {
    return m_kValues.m_kVariants.m_eMajorityReligion;
}

} // namespace GameCore::Cache::City
