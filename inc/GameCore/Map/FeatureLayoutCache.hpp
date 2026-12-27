#pragma once

#include "Libraries.hpp"

namespace GameCore::Map { class FeatureLayout; }

#include "RecycledIDContainer.hpp"

namespace GameCore::Map {

using FeatureLayoutCache = RecycledIDContainer<GameCore::Map::FeatureLayout, 8, 16>;

} // namespace GameCore::Map
