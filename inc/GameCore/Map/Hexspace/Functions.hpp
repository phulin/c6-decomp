#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map::Hexspace {

// XP2 declaration 0x2004ef0
int Distance(int iDX, int iDY);
// XP2 declaration 0x2166b00
int PlotXToX(const GameCore::PlotCoord & kCoord);
// XP2 declaration 0x1fe6c30
int PlotXToX(int iX, int iY);
// XP2 declaration 0x2cfc410
int XToPlotX(const GameCore::PlotCoord & kCoord);
// XP2 declaration 0x1fe6c70
int XToPlotX(int iHexspaceX, int iHexspaceY);

} // namespace GameCore::Map::Hexspace
