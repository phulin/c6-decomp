#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::Player {

struct CounterSpyYieldAward {
    GameCore::YieldTypes m_eYieldType;
    int m_iAmount;
    int m_iPerXLevel;
    // XP2 declaration 0x2af54f0
    AutoVariableString toString() const;
};

} // namespace GameCore::Player
