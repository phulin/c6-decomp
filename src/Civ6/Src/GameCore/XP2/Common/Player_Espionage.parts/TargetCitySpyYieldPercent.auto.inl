#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString TargetCitySpyYieldPercent::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eYieldType=%i, m_iPercent=%i", m_eYieldType, m_iPercent);
    return text;
}
}
