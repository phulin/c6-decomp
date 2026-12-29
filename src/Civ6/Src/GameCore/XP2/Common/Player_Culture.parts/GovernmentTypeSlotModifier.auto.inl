#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Player {
inline AutoVariableString GovernmentTypeSlotModifier::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Govt Type: %i, SlotType: %i, Delta: %i",
        m_eGovernmentType, m_eSlotType, m_iDelta);
    return text;
}
}
