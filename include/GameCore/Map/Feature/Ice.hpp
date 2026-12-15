#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Map::Feature {

class Ice {
public:
    Ice();
    // XP2 declaration 0x2dd98e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    int m_iPlotIndex;  // 0x0
    GameCore::RandomEventTypes m_eIceLossEvent;  // 0x4
};

} // namespace GameCore::Map::Feature
