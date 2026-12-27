#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/GovernmentSlotTypes.hpp"

namespace GameCore::Player {

class GovernmentSlotReplacement {
public:
    GameCore::GovernmentSlotTypes m_eReplacedSlotType;
    GameCore::GovernmentSlotTypes m_eAddedSlotType;
    bool m_bReplacesAll;
    // XP2 declaration 0x2a81a00
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
