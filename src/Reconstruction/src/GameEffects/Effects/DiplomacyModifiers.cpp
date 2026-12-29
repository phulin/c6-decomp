#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_BaseEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ThirdPartyEffects.h"
#include "au/GameEffects/Effects/DiplomacyModifiers.cpp.h"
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

// Linux XP2 RVA 0x2366500
void DiplomacyBaseEffect::AccumulateExtraValue(int extraValue, GameCore::PlayerTypes onPlayer) {
    m_AccumulationValueSet = true;
    m_AccumulationValue = int(unsigned(GetCurrentValue(onPlayer)) + unsigned(extraValue));
    if (int(unsigned(m_AccumulationValue) * unsigned(m_IncrementValue)) < 0)
        m_IncrementValue = int(0u - unsigned(m_IncrementValue));
    if (int(unsigned(m_AccumulationValue) * unsigned(m_ReductionValue)) > 0)
        m_ReductionValue = int(0u - unsigned(m_ReductionValue));
}

// Linux XP2 RVA 0x2368040
void DiplomacySimpleEffect::AttachModifier(int modifierId) {}

// Linux XP2 RVA 0x2368050
void DiplomacySimpleEffect::DetachModifier(int modifierId) {}

// Linux XP2 RVA 0x2434150
const char * DiplomacySimpleEffect::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return m_SimpleModifierDescription.c_str();
}

// Linux XP2 RVA 0x2368240
const char * DiplomacyThirdPartyEffects::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const char* outStr = nullptr;
    switch (m_eEfectType) {
    case TPET_DeclaredSurpriseWarOnFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_FRIEND";
        break;
    case TPET_DenoucedFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_FRIEND";
        break;
    case TPET_DeclaredFriendshipWithFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDHIP_With_FRIEND";
        break;
    case TPET_AlliedWithFriend:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_FRIEND";
        break;
    case TPET_DeclaredSurpriseWarOnEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_SURPRISE_WAR_ON_ENEMY";
        break;
    case TPET_DenouncedEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DENOUNCED_ENEMY";
        break;
    case TPET_DeclaredFriendshipWithEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDSHIP_WITH_ENEMY";
        break;
    case TPET_AlliedWithEnemy:
        outStr = "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ALLIED_WITH_ENEMY";
        break;
    default:
        break;
    }
    return outStr;
}

} // namespace GameEffects::Effects
