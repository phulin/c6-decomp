#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString DiploActionPrereqOverride::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eWarType=%i, m_eCivicType=%i, m_eTechType=%i",
        m_eDiploAction, m_eCivicType, m_eTechType);
    return text;
}
}
