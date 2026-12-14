#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Player {

class TargetCitySpyYieldPercent {
public:
    // XP2 declaration 0x2af5550
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYieldType;  // 0x0
    int m_iPercent;  // 0x4
};

} // namespace xp2::GameCore::Player
