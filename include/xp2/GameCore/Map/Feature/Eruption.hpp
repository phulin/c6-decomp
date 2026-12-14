#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Feature {

class Eruption {
public:
    // XP2 declaration 0x2dd9750
    Eruption();
private:
    int m_iTurn;  // 0x0
    int m_iDuration;  // 0x4
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x8
};

} // namespace xp2::GameCore::Map::Feature
