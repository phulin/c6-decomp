#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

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
