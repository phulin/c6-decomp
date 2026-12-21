#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Governor/Instance.hpp"

// Linux XP2 RVA 0x2b0d770
void GameCore::Governor::Instance::SetID(int value) { this->m_iGovernorID = value; }

// Linux XP2 RVA 0x2b0d790
void GameCore::Governor::Instance::SetType(GameCore::GovernorTypes value) { this->m_eGovernorType = value; }

// Linux XP2 RVA 0x2b0d780
void GameCore::Governor::Instance::SetOwner(GameCore::PlayerTypes value) { this->m_eOwningPlayer = value; }

// Linux XP2 RVA 0x2b0d7b0
void GameCore::Governor::Instance::SetGovernCityState(bool value) { this->m_bGovernCityState = value; }

// Linux XP2 RVA 0x2b0d830
void GameCore::Governor::Instance::SetAssignToMajorCiv(bool value) { this->m_bAssignToMajor = value; }

// Linux XP2 RVA 0x242bbe0
void GameCore::Governor::Instance::ChangeAlliancePoints(int value) { this->m_iAlliancePoints += value; }

// Linux XP2 RVA 0x242bf00
void GameCore::Governor::Instance::ChangeIgnoreIdentityPressure(int value) { this->m_iIgnoreIdentityPressure += value; }

// Linux XP2 RVA 0x2bd3e30
int GameCore::Governor::Instance::GetFeatureNoImprovementAppealModifier() const { return m_iFeatureNoImprovementAppealModifier; }

// Linux XP2 RVA 0x242b720
void GameCore::Governor::Instance::ChangeFeatureNoImprovementAppealModifier(int value) { this->m_iFeatureNoImprovementAppealModifier += value; }

// Linux XP2 RVA 0x242cb10
void GameCore::Governor::Instance::ChangePreventStructuralDamage(int value) { this->m_iPreventStructuralDamage += value; }

// Linux XP2 RVA 0x2b74f40
int GameCore::Governor::Instance::GetResourcePowerProvidedChange() const { return m_iResourcePowerProvidedChange; }

// Linux XP2 RVA 0x242b250
void GameCore::Governor::Instance::ChangeResourcePowerProvidedChange(int value) { this->m_iResourcePowerProvidedChange += value; }

// Linux XP2 RVA 0x242b230
void GameCore::Governor::Instance::ChangeFaithPurchaseDistricts(int value) { this->m_iFaithPurchaseDistricts += value; }

// Linux XP2 RVA 0x2bf56b0
int GameCore::Governor::Instance::GetExtraHeal() const { return m_iExtraHeal; }

// Linux XP2 RVA 0x242b700
void GameCore::Governor::Instance::ChangeExtraHeal(int value) { this->m_iExtraHeal += value; }

namespace GameCore::Governor {

// Linux XP2 RVA 0x2879160
bool Instance::GetIgnoreIdentityPressure() const {
    return m_iIgnoreIdentityPressure > 0;
}

// Linux XP2 RVA 0x2a137d0
bool Instance::GetPreventStructuralDamage() const {
    return m_iPreventStructuralDamage > 0;
}

// Linux XP2 RVA 0x2705c60
bool Instance::GetCanFaithPurchaseDistricts() const {
    return m_iFaithPurchaseDistricts > 0;
}

// Linux XP2 RVA 0x2b0da20
void Instance::ClearAssignedCityID() {
    m_AssignedCityID.Reset();
}

// Linux XP2 RVA 0x2a375f0
void Instance::AddModifiedGrievancePoints(int iDelta, int iTurns) {
    const GrievenceScoreModifier entry{iDelta, iTurns};
    m_aGrievanceScore.push_back(entry);
}

namespace Detail {

void RemoveGrievances(GrievenceScoreModifierList& scores, int iDelta, int iTurns) {
    auto original = scores;
    scores.clear();
    for (const auto& entry : original) {
        if (entry.m_iScore != iDelta || entry.m_iTurns != iTurns)
            scores.push_back(entry);
    }
}

} // namespace Detail

// Linux XP2 RVA 0x2a37610
void Instance::RemoveModifiedGrievancePoints(int iDelta, int iTurns) {
    Detail::RemoveGrievances(m_aGrievanceScore, iDelta, iTurns);
}

// Linux XP2 RVA 0x2a36cc0
void Instance::Uninitialize() {
    m_EstablishedCities.clear();
    m_abPromotionsEarned.clear();
    m_aGrievanceScore.clear();
}

// Linux XP2 RVA 0x2a375b0
void Instance::ChangeIdentityPerTitle(int iDelta) {
    m_iIdentityPerTitle += iDelta;
    Reporting::Event::Type event(0xcb6c9e05u);
    const int owner = static_cast<int>(GetOwner());
    Reporting::Event::Send(event, owner, static_cast<int>(GetType()));
}

} // namespace GameCore::Governor
