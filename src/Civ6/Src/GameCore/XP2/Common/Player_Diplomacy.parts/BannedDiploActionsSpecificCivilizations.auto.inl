#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString BannedDiploActionsSpecificCivilizations::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eDiplocation=%i, m_eCivilization=%i", m_eDiploAction, m_eCivilization);
    return text;
}
}
