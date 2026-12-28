#pragma once
#include "GameCore/Player/OffMapSpy.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString OffMapSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iNameIndex=%i, m_iLevel=%i, m_iExperiencePoints=%i, m_iReturnTurn=%i, m_aiController=%i, m_iOldUnitID=%i",
        m_iNameIndex, m_iLevel, m_iExperiencePoints, m_iReturnTurn, m_aiController, m_iOldUnitID);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}
}
