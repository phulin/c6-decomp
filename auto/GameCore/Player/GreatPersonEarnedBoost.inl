#pragma once
#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString GreatPersonEarnedBoost::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eGreatPersonClass=%i, m_bTechBoost=%i, m_bOtherPlayers=%i",
        m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return text;
}
}
