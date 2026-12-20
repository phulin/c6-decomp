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
