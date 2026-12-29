#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Game {
inline AutoVariableString GrievanceLogItem::toString() const {
    AutoVariableString text;
    text.sprintf("m_eTarget=%i, m_eInitiator=%i, m_iGameTurn=%i, m_iAmount=%i, m_szDescriptionKey=%s, m_szDescArgKey=%s",
        m_eTarget, m_eInitiator, m_iGameTurn, m_iAmount, m_szDescriptionKey.c_str(),
        m_szDescArgKey.c_str());
    return text;
}
}
