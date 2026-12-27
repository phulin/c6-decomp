#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/PolicyTypes.hpp"

namespace GameCore::Player {

class GovernmentSlot {
public:
    GameCore::GovernmentSlotTypes m_eSlotType;
    GameCore::PolicyTypes m_ePolicyType;
    // XP2 declaration 0x2a819a0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
