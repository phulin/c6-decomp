#include "GameCore/Cache/Player/Culture.hpp"
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "Localization/String.hpp"

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27a1050
int Culture::GetTurnsLeft() const {
    return m_kValues.m_Variants.m_iTurnsLeft;
}

// Linux XP2 RVA 0x27a1070
bool Culture::HasCivic(GameCore::CivicTypes civic) const {
    const auto index = static_cast<unsigned>(civic);
    return index < m_kValues.m_abHasCivic.size() && m_kValues.m_abHasCivic[index];
}

// Linux XP2 RVA 0x27a10b0
const GameCore::Analysis::Civic::CivicPath & Culture::GetResearchQueue() const {
    return m_kValues.m_kCivicsQueue;
}

// Linux XP2 RVA 0x27a12e0
int Culture::GetExtraTradeRouteTourismModifier() const {
    return m_kValues.m_Variants.m_iExtraTradeRouteTourismModifier;
}

// Linux XP2 RVA 0x27a1530
bool Culture::CanTriggerBoost(GameCore::CivicTypes civic) const {
    const auto index = static_cast<unsigned>(civic);
    return index < m_kValues.m_abBoostTriggered.size() && m_kValues.m_abCanTriggerBoost[index];
}

// Linux XP2 RVA 0x27a15e0
bool Culture::HasBoostBeenTriggered(GameCore::TechTypes civic) const {
    const auto index = static_cast<unsigned>(civic);
    return index < m_kValues.m_abBoostTriggered.size() && m_kValues.m_abBoostTriggered[index];
}

// Linux XP2 RVA 0x27a18b0
bool Culture::IsCivicRevealed(GameCore::CivicTypes civic) const {
    const auto index = static_cast<unsigned>(civic);
    return index < m_kValues.m_abCivicRevealed.size() && m_kValues.m_abCivicRevealed[index];
}

// Linux XP2 RVA 0x27ca140
void Culture::Uninitialize() {
    m_kValues.m_kCivicsQueue.clear();
}

// Linux XP2 RVA 0x27ca470
void Culture::Update(const GameCore::Cache::PlayerCulture::EventStream::Entry & event, bool) {
    m_kValues = event.m_kValues;
    m_kValues.m_kCivicsQueue = event.m_kValues.m_kCivicsQueue;
    m_TurnsLeftForCivic = event.m_TurnsLeftForCivic;
}

// Linux XP2 RVA 0x27ca5e0
int Culture::GetStaycationers() const {
    return m_kValues.m_Variants.m_iStaycationers;
}

// Linux XP2 RVA 0x27ca5f0
int Culture::GetTouristsTo() const {
    return m_kValues.m_Variants.m_iTouristsTo;
}

// Linux XP2 RVA 0x27ca6d0
int Culture::GetCurrentGovernment() const {
    return m_kValues.m_Variants.m_iCurrentGovernment;
}

// Linux XP2 RVA 0x27ca6e0
bool Culture::IsInAnarchy() const {
    return m_kValues.m_Variants.m_bAnarchy;
}

// Linux XP2 RVA 0x27ca6f0
int Culture::GetNumPolicySlots() const {
    return m_kValues.m_Variants.m_iNumPolicySlots;
}

// Linux XP2 RVA 0x27ca700
int Culture::GetNumPolicySlotsOpen() const {
    return m_kValues.m_Variants.m_iNumPolicySlotsOpen;
}

// Linux XP2 RVA 0x27ca710
int Culture::GetNumPoliciesUnlocked() const {
    return m_kValues.m_Variants.m_iNumPoliciesUnlocked;
}

// Linux XP2 RVA 0x27cada0
int Culture::GetProgressingCivic() const {
    return static_cast<int>(m_kValues.m_Variants.m_iProgressingCivic);
}

// Linux XP2 RVA 0x27cadb0
int Culture::GetTurnsLeft(GameCore::CivicTypes civic) const {
    const int index = static_cast<int>(civic);
    if (index < 0 || index >= static_cast<int>(m_TurnsLeftForCivic.size())) return -1;
    return m_TurnsLeftForCivic[index];
}

// Linux XP2 RVA 0x27cb030
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x27cb040
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ca0b0
Culture::~Culture() = default;

} // namespace GameCore::Cache::Player
