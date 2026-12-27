#pragma once

#include "Libraries.hpp"

class AutoVariableString;

#include "GameCore/RandomEventTypes.hpp"

namespace GameCore::Map::Feature {

struct Ice {
    int m_iPlotIndex;
    GameCore::RandomEventTypes m_eIceLossEvent;
    // XP2 declaration 0x2dd98e0
    AutoVariableString toString() const;
    // XP2 declaration 0x2dd9840
    Ice();
};

} // namespace GameCore::Map::Feature
