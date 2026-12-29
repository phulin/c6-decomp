#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString BasePromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eUnit = %i, m_ePromotion = %i, m_iCount = %i", m_eUnit, m_ePromotion, m_iCount);
    return text;
}
}
