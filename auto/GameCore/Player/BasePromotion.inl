#pragma once
#include "GameCore/Player/BasePromotion.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString BasePromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eUnit = %i, m_ePromotion = %i, m_iCount = %i", m_eUnit, m_ePromotion, m_iCount);
    return text;
}
}
