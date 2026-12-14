#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::Map::Feature {

class Ice {
public:
    // XP2 declaration 0x2dd9840
    Ice();
    // XP2 declaration 0x2dd98e0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    int m_iPlotIndex;  // 0x0
    GameCore::RandomEventTypes m_eIceLossEvent;  // 0x4
};

} // namespace GameCore::Map::Feature
