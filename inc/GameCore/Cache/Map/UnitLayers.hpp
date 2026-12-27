#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Cache::Map {

enum class UnitLayers : uint { PRIMARY_UNIT_LAYER_ID = 0, INVALID_UNIT_LAYER = static_cast<uint>(-1), };

} // namespace GameCore::Cache::Map
