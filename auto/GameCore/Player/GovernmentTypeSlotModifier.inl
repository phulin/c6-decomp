#pragma once
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::Player {
inline AutoVariableString GovernmentTypeSlotModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Govt Type: %i, SlotType: %i, Delta: %i",
        m_eGovernmentType, m_eSlotType, m_iDelta);
    return text;
}
}
