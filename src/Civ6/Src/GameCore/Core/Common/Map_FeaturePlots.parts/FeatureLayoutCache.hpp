#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class FeatureLayout; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map {

using FeatureLayoutCache = RecycledIDContainer<GameCore::Map::FeatureLayout, 8, 16>;

} // namespace GameCore::Map
