#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Player {

class TargetCitySpyYieldPercent {
public:
    // XP2 declaration 0x2af5550
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYieldType;  // 0x0
    int m_iPercent;  // 0x4
};

} // namespace GameCore::Player
