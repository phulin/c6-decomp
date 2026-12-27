#pragma once

#include "Libraries.hpp"

#include "GameCore/YieldTypes.hpp"

namespace GameCore::Map::Feature {

struct ExtraYield {
    GameCore::YieldTypes m_eYield;
    int m_iAmount;
};

} // namespace GameCore::Map::Feature
