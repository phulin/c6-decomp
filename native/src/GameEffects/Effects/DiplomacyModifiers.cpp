#include "FixedPointT.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/DiplomacyBaseEffect.hpp"
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
#include "GameEffects/Effects/DiplomacyThirdPartyEffects.hpp"
#include <cstring>
#include <iterator>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2366290
void DiplomacyBaseEffect::BeforeUpdate(int modifierId) {
    m_modifierId = modifierId;
}

// Linux XP2 RVA 0x23662a0
void DiplomacyBaseEffect::AfterUpdate(int modifierId) {}

// Linux XP2 RVA 0x23667f0
GameEffects::Instance & DiplomacyBaseEffect::GetGameEffects() {
    return *m_pGameEffects;
}

// Linux XP2 RVA 0x235f5b0
void DiplomacyBaseEffect::SetModifierValue(int value) {
    m_AccumulationValueSet = true;
    m_AccumulationValue = value;
}

// Linux XP2 RVA 0x2366500
void DiplomacyBaseEffect::AccumulateExtraValue(int extraValue, GameCore::PlayerTypes onPlayer) {
    m_AccumulationValueSet = true;
    m_AccumulationValue = int(unsigned(GetCurrentValue(onPlayer)) + unsigned(extraValue));
    if (int(unsigned(m_AccumulationValue) * unsigned(m_IncrementValue)) < 0)
        m_IncrementValue = int(0u - unsigned(m_IncrementValue));
    if (int(unsigned(m_AccumulationValue) * unsigned(m_ReductionValue)) > 0)
        m_ReductionValue = int(0u - unsigned(m_ReductionValue));
}

// Linux XP2 RVA 0x2423570
const GameEffects::PlayerReference DiplomacyBaseEffect::GetOwner() const {
    return m_playerOwner;
}

// Linux XP2 RVA 0x235f7d0
int DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes other) const {
    return m_playerOwner->GetDiplomacy().GetBlackboard().GetDiplomaticModifierFrom(
        other, GameCore::DiplomaticVisibilityTypes(-1), m_modifierId).AsInt();
}

// Linux XP2 RVA 0x24239d0
int DiplomacyBaseEffect::GetMaxValue() const {
    return m_MaxValue;
}

// Linux XP2 RVA 0x24236f0
void DiplomacyBaseEffect::SetMaxValue(int max) {
    m_MaxValue = max;
}

// Linux XP2 RVA 0x2423700
void DiplomacyBaseEffect::SetInitialValue(int val) {
    m_InitialValue = val;
}

// Linux XP2 RVA 0x2423720
void DiplomacyBaseEffect::SetIncrementTurns(int turns) {
    m_IncrementTurns = turns;
}

// Linux XP2 RVA 0x2423710
void DiplomacyBaseEffect::SetIncrementValue(int val) {
    m_IncrementValue = val;
}

// Linux XP2 RVA 0x2368040
void DiplomacySimpleEffect::AttachModifier(int modifierId) {}

// Linux XP2 RVA 0x2368050
void DiplomacySimpleEffect::DetachModifier(int modifierId) {}

// Linux XP2 RVA 0x2434150
const char * DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return m_SimpleModifierDescription.c_str();
}

// Linux XP2 RVA 0x24237f0
int DiplomacySimpleEffect::GetMessageThrottleTurns() const {
    return m_MessageThrottleTurns;
}

// Linux XP2 RVA 0x2368240
const char * DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    static constexpr const char* keys[] = {
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDHIP_With_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_FRIEND",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDSHIP_WITH_ENEMY",
        "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_ENEMY",
    };
    const auto index = unsigned(m_eEfectType) - 1;
    return index < std::size(keys) ? keys[index] : nullptr;
}

// Linux XP2 RVA 0x2368160
GameEffects::Effects::DiplomacyThirdPartyEffects::ThirdPartyEffectType DiplomacyThirdPartyEffects::ConvertTPETNameToEnum(const char * pTPETName) {
    if (!std::strcmp(pTPETName, "DeclaredSurpriseWarOnFriend")) return TPET_DeclaredSurpriseWarOnFriend;
    if (!std::strcmp(pTPETName, "DenoucedFriend")) return TPET_DenoucedFriend;
    if (!std::strcmp(pTPETName, "DeclaredFriendshipWithFriend")) return TPET_DeclaredFriendshipWithFriend;
    if (!std::strcmp(pTPETName, "AlliedWithFriend")) return TPET_AlliedWithFriend;
    if (!std::strcmp(pTPETName, "DeclaredSurpriseWarOnEnemy")) return TPET_DeclaredSurpriseWarOnEnemy;
    if (!std::strcmp(pTPETName, "DenouncedEnemy")) return TPET_DenouncedEnemy;
    if (!std::strcmp(pTPETName, "DeclaredFriendshipWithEnemy")) return TPET_DeclaredFriendshipWithEnemy;
    if (!std::strcmp(pTPETName, "AlliedWithEnemy")) return TPET_AlliedWithEnemy;
    return TPET_NONE;
}

} // namespace GameEffects::Effects
