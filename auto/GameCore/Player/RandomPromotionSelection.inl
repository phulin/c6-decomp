#pragma once
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString RandomPromotionSelection::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iTimesSelected = %i", m_ePromotion, m_iTimesSelected);
    return text;
}
}
