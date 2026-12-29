#pragma once
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_TooltippedTrackedValue.h"
namespace GameEffects::Effects {
inline GameCore::FixedPoint TooltippedTrackedValue::GetChangeAmount() {
    if (!m_Divisor) m_Divisor = 1;
    return GameCore::FixedPoint(m_Amount / m_Divisor);
}
}
