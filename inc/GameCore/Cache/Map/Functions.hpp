#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore { struct PlotCoord; }

#include "GameCore/DirectionTypes.hpp"

namespace GameCore::Cache::Map {

// XP2 declaration 0x278b120
int CoordRange(int iCoord, int iRange, bool bWrap);
// XP2 declaration 0x27c3b10
GameCore::Cache::Map::Instance & EditInstance();
// XP2 declaration 0x278a4a0
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord & kCoord, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x27c3b00
const GameCore::Cache::Map::Instance & GetInstance();

} // namespace GameCore::Cache::Map
