#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GovernmentSlotReplacement::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Replaced Slot: %d, Added Slot: %d", m_eReplacedSlotType, m_eAddedSlotType);
    return text;
}
}
