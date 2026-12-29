#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::WorldBuilder::ModeTypes {

enum class Type : uint { INVALID = 0, SET_VISIBILITY = static_cast<uint>(-1205062626), PLACE_BUILDINGS = 1032161110, PLACE_CITIES = static_cast<uint>(-555533967), PLACE_CLIFFS = static_cast<uint>(-1811862083), PLACE_CONTINENTS = 1637936366, PLACE_DISTRICTS = static_cast<uint>(-818468563), PLACE_FEATURES = 62733553, PLACE_WONDERS = 1364696994, PLACE_IMPROVEMENTS = static_cast<uint>(-1804095015), PLACE_RESOURCES = 1219680863, PLACE_RIVERS = static_cast<uint>(-1325834954), PLACE_ROUTES = 896223913, PLACE_START_POSITIONS = 666813934, PLACE_TERRAIN = static_cast<uint>(-595600634), PLACE_TERRAIN_OWNER = static_cast<uint>(-1669482440), PLACE_UNITS = 899024715, };

} // namespace GameCore::WorldBuilder::ModeTypes

namespace GameCore::WorldBuilder::SignalTypes {

enum class Type : uint { INVALID = 0, MODE_CHANGE = static_cast<uint>(-790177521), };

} // namespace GameCore::WorldBuilder::SignalTypes
