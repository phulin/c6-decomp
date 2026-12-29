#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x203af60
inline GameCore::AI::GameEffectAnalyzer & GlobalAi::GetEffectAnalyzer() { return m_gameEffectsAnalyzer; }

// Linux XP2 RVA 0x201cd20
inline GameCore::AI::Control::Factory & GlobalAi::GetControlFactory() {
    return m_controlFactory.edit();
}

// Linux XP2 RVA 0x28e1440
inline GameCore::AI::MayhemTracker & GlobalAi::GetMayhemTracker() {
    return m_mayhemTracker.edit();
}

} // namespace GameCore::AI
