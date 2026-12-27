#pragma once
#include "GameEffects/Effects/DiplomacySimpleEffect.hpp"
namespace GameEffects::Effects {
inline int DiplomacySimpleEffect::GetMessageThrottleTurns() const {
    return m_MessageThrottleTurns;
}
}
