#pragma once
#include "GameEffects/Effects/TooltippedTrackedValue.hpp"
namespace GameEffects::Effects {
inline GameCore::FixedPoint TooltippedTrackedValue::GetChangeAmount() {
    if (!m_Divisor) m_Divisor = 1;
    return GameCore::FixedPoint(m_Amount / m_Divisor);
}
}
