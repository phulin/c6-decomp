#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_BaseEffect.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ThirdPartyEffects.h"
namespace GameEffects::Effects {
inline DiplomacyBaseEffect::DiplomacyBaseEffect()
    : m_ScoreVisibility(0), m_ReasonVisibility(1), m_ReductionValue(0), m_ReductionTurns(0),
      m_pGameEffects(nullptr), m_modifierId(0), m_playerOwner(nullptr), m_InitialValue(0),
      m_MaxValue(0), m_IncrementValue(0), m_IncrementTurns(0), m_AccumulationValueSet(false),
      m_AccumulationValue(0), m_accumulates(false), m_updateWhileDead(true) {}
}
namespace GameEffects::Effects {
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetModifierValue(int value) {
    m_AccumulationValueSet = true;
    m_AccumulationValue = value;
}
}
namespace GameEffects::Effects {
inline const GameEffects::PlayerReference DiplomacyBaseEffect::GetOwner() const {
    return m_playerOwner;
}
}
namespace GameEffects::Effects {
inline int DiplomacyBaseEffect::GetCurrentValue(GameCore::PlayerTypes other) const {
    return m_playerOwner->GetDiplomacy().GetBlackboard().GetDiplomaticModifierFrom(
        other, GameCore::DiplomaticVisibilityTypes(-1), m_modifierId).AsInt();
}
}
namespace GameEffects::Effects {
inline int DiplomacyBaseEffect::GetMaxValue() const {
    return m_MaxValue;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetMaxValue(int max) {
    m_MaxValue = max;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetInitialValue(int val) {
    m_InitialValue = val;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetIncrementTurns(int turns) {
    m_IncrementTurns = turns;
}
}
namespace GameEffects::Effects {
inline void DiplomacyBaseEffect::SetIncrementValue(int val) {
    m_IncrementValue = val;
}
}
