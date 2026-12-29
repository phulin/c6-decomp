#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString RandomPromotionSelection::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iTimesSelected = %i", m_ePromotion, m_iTimesSelected);
    return text;
}
}
