#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Map::Feature {

class Eruption {
public:
    Eruption();
    Eruption(int turn, int duration, int severity);
    bool operator==(const Eruption&) const = default;
    int m_iTurn;  // 0x0
    int m_iDuration;  // 0x4
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x8
};

} // namespace GameCore::Map::Feature
