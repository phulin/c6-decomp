#pragma once
#include "GameCore/Player/ProposedPromotion.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString ProposedPromotion::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_ePromotion = %i, m_iUnitID = %i", m_ePromotion, m_iUnitID);
    return text;
}
}
