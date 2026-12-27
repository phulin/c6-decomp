#pragma once

#include "Libraries.hpp"

#include "GameCore/RandomEventSeverityTypes.hpp"

namespace GameCore::Map::Feature {

struct Eruption {
    int m_iTurn;
    int m_iDuration;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    // XP2 declaration 0x2dd9750
    Eruption();
};

} // namespace GameCore::Map::Feature
