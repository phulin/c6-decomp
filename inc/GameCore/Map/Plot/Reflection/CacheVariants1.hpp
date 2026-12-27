#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot::Reflection {

struct CacheVariants1 {
    bool m_bValidFoundLocation : 1;
    bool m_bChokepoint : 1;
    bool m_bWorkedOverride : 1;
    char m_cWorkerCount;
    char m_iMovementCost;
    char m_iDefenseModifier;
};

} // namespace GameCore::Map::Plot::Reflection
