#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GreatPersonEarnedBoost::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eGreatPersonClass=%i, m_bTechBoost=%i, m_bOtherPlayers=%i",
        m_eGreatPersonClass, m_bTechBoost, m_bOtherPlayers);
    return text;
}
}
