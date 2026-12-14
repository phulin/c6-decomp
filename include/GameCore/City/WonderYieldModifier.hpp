#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::City {

class WonderYieldModifier {
public:
    // XP2 declaration 0x2863380
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::YieldTypes m_eYield;  // 0x0
    int m_iModifier;  // 0x4
};

} // namespace GameCore::City
