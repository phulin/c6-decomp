#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::Player {
inline PolicyFavor::PolicyFavor()
    : m_ePolicy(PolicyTypes(-1)), m_iFavorPerTurn(0) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString PolicyFavor::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_ePolicy: %i, m_iFavorPerTurn: %i", m_ePolicy, m_iFavorPerTurn);
    return text;
}
}
