#pragma once

#include "Libraries.hpp"

#include "GameCore/Containers/IntVector.hpp"

namespace GameCore::Map::Reflection {

struct Resources1 {
    GameCore::Containers::IntVector m_aiResourceCount;
    GameCore::Containers::IntVector m_aiLandResourceCount;
};

} // namespace GameCore::Map::Reflection
