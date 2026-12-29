#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
namespace GameEffects::Effects {
inline int DiplomacySimpleEffect::GetMessageThrottleTurns() const {
    return m_MessageThrottleTurns;
}
}
