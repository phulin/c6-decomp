#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class CounterSpyYieldAward {
public:
    // XP2 declaration 0x2af54f0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYieldType;  // 0x0
    int m_iAmount;  // 0x4
    int m_iPerXLevel;  // 0x8
};

} // namespace xp2::GameCore::Player
