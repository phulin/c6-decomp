#pragma once
#include "GameCore/Player/GovernmentSlot.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString GovernmentSlot::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("SlotType: %i, Policy Type: %i", m_eSlotType, m_ePolicyType);
    return text;
}
}
