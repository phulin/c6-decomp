#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Map {

enum class UnitLayers : uint { ANY_LAYER = static_cast<uint>(-1), INVALID_UNIT_LAYER = static_cast<uint>(-1), PRIMARY_UNIT_LAYER_ID = 0, };

} // namespace GameCore::Map
