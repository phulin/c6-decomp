#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "Types/Vector.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/City/Religion.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2428620
void GameCore::City::Religion::SetReligionIgnoreCombat(bool bNewValue) {
    this->m_bReligionIgnoreCombat = bNewValue;
}

// Linux XP2 RVA 0x2428640
void GameCore::City::Religion::SetReligionIgnorePressure(bool bNewValue) {
    this->m_bReligionIgnorePressure = bNewValue;
}

// Linux XP2 RVA 0x271fad0
int GameCore::City::Religion::GetTurnsToNextReligion() const {
    return m_iTurnsToNextReligion;
}

// Linux XP2 RVA 0x28c2cb0
void GameCore::City::Religion::Uninitialize() {
}

// Linux XP2 RVA 0x28c2d40
void GameCore::City::Religion::DoFoundCity() {
}

// Linux XP2 RVA 0x2b625c0
bool GameCore::City::Religion::IsReligionIgnorePressure() const {
    return m_bReligionIgnorePressure;
}

// Linux XP2 RVA 0x2b62620
bool GameCore::City::Religion::IsReligionIgnoreCombat() const {
    return m_bReligionIgnoreCombat;
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c4e30
void Religion::SetNextReligionDirty() {
    m_eNextReligion = static_cast<ReligionTypes>(-1);
    m_iTurnsToNextReligion = -1;
}

// Linux XP2 RVA 0x2428660
void Religion::ChangePressureModifier(int iDelta) {
    m_iPressureModifier += iDelta;
}

// Linux XP2 RVA 0x2be22e0
int Religion::GetReligiousCombatBonus() const {
    return m_iReligiousCombatBonus;
}

// Linux XP2 RVA 0x2428680
void Religion::ChangeReligiousCombatBonus(int iDelta) {
    m_iReligiousCombatBonus += iDelta;
}

// Linux XP2 RVA 0x2bf5670
int Religion::GetExtraReligiousHeal() const {
    return m_iExtraReligiousHeal;
}

// Linux XP2 RVA 0x24286a0
void Religion::ChangeExtraReligiousHeal(int iDelta) {
    m_iExtraReligiousHeal += iDelta;
}

// Linux XP2 RVA 0x28bcd40
int Religion::GetNumExtraPromotions() const {
    return m_iNumExtraPromotions;
}

// Linux XP2 RVA 0x2420440
void Religion::ChangeNumExtraPromotions(int iDelta) {
    m_iNumExtraPromotions += iDelta;
}

// Linux XP2 RVA 0x28c2bf0
Religion::Religion() {
    m_eMajorityReligion = ReligionTypes::NO_RELIGION;
    m_ePreviousRealReligion = ReligionTypes::NO_RELIGION;
    m_eNextReligion = ReligionTypes::NO_RELIGION;
    m_iTurnsToNextReligion = 0;
    m_iPressureModifier = 0;
    m_iReligiousCombatBonus = 0;
    m_iExtraReligiousHeal = 0;
    m_bReligionIgnorePressure = false;
    m_bReligionIgnoreCombat = false;
    m_iNumExtraPromotions = 0;
}

// Linux XP2 RVA 0x28c2c50
Religion::~Religion() = default;

// Linux XP2 RVA 0x28c2c70
void Religion::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    m_ReligionStatus.clear();
}

// Linux XP2 RVA 0x28c2cc0
const GameCore::Player::Instance & Religion::GetPlayer() const {
    return Player::Manager::Get().GetPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28c2d00
GameCore::Player::Instance & Religion::EditPlayer() {
    return Player::Manager::Edit().EditPlayer(GetCity().GetOwner());
}

// Linux XP2 RVA 0x28c4e10
void Religion::SetMajorityReligion(GameCore::ReligionTypes eNewReligion) {
    if (m_eMajorityReligion != ReligionTypes::NO_RELIGION)
        m_ePreviousRealReligion = m_eMajorityReligion;
    m_eMajorityReligion = eNewReligion;
}

// Linux XP2 RVA 0x28c3420
GameCore::BeliefTypes Religion::GetActivePantheon() const {
    return GetPlayer().GetReligion().GetPantheon();
}

// Linux XP2 RVA 0x28c38a0
void Religion::RemoveOtherReligions(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::PlayerTypes eResponsiblePlayer) {
    GetMajorityReligion();
    RemoveOtherReligionsFromList(eReligion, iRemovalPercent, m_ReligionStatus);
}

// Linux XP2 RVA 0x28c4770
void Religion::RemoveOtherReligionsFromList(GameCore::ReligionTypes eReligion, int iRemovalPercent, GameCore::City::ReligionInCityList & cityReligions) {
    GameCore::City::ReligionInCityList oldReligions(cityReligions);
    cityReligions.clear();

    const int iOtherReligionPercent = 100 - iRemovalPercent;
    for (auto it = oldReligions.begin(); it != oldReligions.end(); ++it) {
        int iPercent = iOtherReligionPercent;
        if (it->m_eReligion == eReligion)
            iPercent = 100;
        if (it->m_eReligion == GameCore::ReligionTypes::NO_RELIGION)
            iPercent = 100;

        if (iPercent > 0) {
            it->m_xPressure = it->m_xPressure * GameCore::FixedPoint(iPercent) / GameCore::FixedPoint(100);
            cityReligions.push_back(*it);
        }
    }
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c3440
bool Religion::HasHolySite() const {
    const auto& districts = Definitions::GetDistrictDefinitions();
    for (auto it = districts.begin(); it != districts.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetDistricts().HasDistrict(DistrictTypes((*it)->GetCollectionIndex()), true, false))
            return true;
    }
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (auto it = buildings.begin(); it != buildings.end(); ++it) {
        if ((*it)->IsAllowsHolyCity() &&
            GetCity().GetBuildings().HasBuilding(BuildingTypes((*it)->GetCollectionIndex())))
            return true;
    }
    return false;
}

} // namespace GameCore::City
