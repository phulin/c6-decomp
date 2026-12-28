#pragma once
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString GovernmentSlotReplacement::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Replaced Slot: %d, Added Slot: %d", m_eReplacedSlotType, m_eAddedSlotType);
    return text;
}
}
