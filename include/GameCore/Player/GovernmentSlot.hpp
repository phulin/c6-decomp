#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class GovernmentSlot {
public:
    // XP2 declaration 0x2a819a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    friend class GameCore::Cache::Player::Culture;
    GameCore::GovernmentSlotTypes m_eSlotType;  // 0x0
    GameCore::PolicyTypes m_ePolicyType;  // 0x4
};

} // namespace GameCore::Player
