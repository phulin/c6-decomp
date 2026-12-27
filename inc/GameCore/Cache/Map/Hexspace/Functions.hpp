#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::Hexspace {

// XP2 declaration 0x278b0c0
int PlotXToX(int iX, int iY);
// XP2 declaration 0x278b100
int XToPlotX(int iHexspaceX, int iHexspaceY);

} // namespace GameCore::Cache::Map::Hexspace
