#pragma once

#include "Libraries.hpp"

#include "GameCore/RandomEventSeverityTypes.hpp"

namespace GameCore::Map::Reflection {

struct RiverFlood1 {
    int m_iTurn;
    int m_iDuration;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    bool m_bMitigated;
};

} // namespace GameCore::Map::Reflection
