#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/YieldTypes.hpp"

namespace GameCore::City {

struct WonderYieldModifier {
    GameCore::YieldTypes m_eYield;
    int m_iModifier;
    // XP2 declaration 0x2863380
    AutoVariableString toString() const;
};

} // namespace GameCore::City
