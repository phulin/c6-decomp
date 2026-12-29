#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
namespace GameCore::Player {
inline AutoVariableString IncursionData::toString() const {
    AutoVariableString text;
    text.sprintf("m_TurnMade=%d", m_TurnMade);
    return text;
}
}
