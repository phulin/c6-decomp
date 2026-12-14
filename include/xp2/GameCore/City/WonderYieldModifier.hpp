#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class WonderYieldModifier {
public:
    // XP2 declaration 0x2863380
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iModifier;  // 0x4
};

} // namespace xp2::GameCore::City
