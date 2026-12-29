#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DiploVisibilityAddition::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iAmount=%i, m_eSource=%i, m_eSourceType=%i",
        m_iAmount, m_eSource, m_eSourceType);
    return text;
}
}
