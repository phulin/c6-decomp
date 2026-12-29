#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GovernmentSlot::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("SlotType: %i, Policy Type: %i", m_eSlotType, m_ePolicyType);
    return text;
}
}
