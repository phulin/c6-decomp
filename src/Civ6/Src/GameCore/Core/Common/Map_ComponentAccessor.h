#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Component { class IInstance; }
namespace GameCore::Map { class IInstance; }

namespace GameCore::Map {

using CreateComponentFunc = std::function<GameCore::Map::Component::IInstance *(GameCore::Map::IInstance *)>;

} // namespace GameCore::Map
