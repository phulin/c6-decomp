#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class CounterSpyYieldAward {
public:
    // XP2 declaration 0x2af54f0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYieldType;  // 0x0
    int m_iAmount;  // 0x4
    int m_iPerXLevel;  // 0x8
};

} // namespace GameCore::Player
