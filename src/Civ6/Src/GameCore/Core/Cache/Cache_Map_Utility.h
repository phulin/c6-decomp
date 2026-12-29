#pragma once

namespace GameCore::Cache::Map::Hexspace {

// XP2 declaration 0x278b0c0
int PlotXToX(int iX, int iY);
// XP2 declaration 0x278b100
int XToPlotX(int iHexspaceX, int iHexspaceY);

} // namespace GameCore::Cache::Map::Hexspace

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Map::Hexspace {

class Direction {
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
public:
    static const int * X();
    // XP2 declaration 0x278b0e0
    static const int X(GameCore::DirectionTypes eDirection);
    static const int * Y();
    // XP2 declaration 0x278b0f0
    static const int Y(GameCore::DirectionTypes eDirection);
    static GameCore::DirectionTypes * TurnLeft();
    static GameCore::DirectionTypes TurnLeft(int);
    static GameCore::DirectionTypes * TurnRight();
    static GameCore::DirectionTypes TurnRight(int);
};

} // namespace GameCore::Cache::Map::Hexspace

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
namespace GameCore::Cache::Map {

inline PlotCoord GetAdjacentPlotCoord(const PlotCoord& location, DirectionTypes direction,
                               int width, int height, bool wrapX, bool wrapY) {
    return GameCore::Map::GetAdjacentPlotCoord(location, direction, width, height, wrapX, wrapY);
}

} // namespace GameCore::Cache::Map
#endif

namespace GameCore::Cache::Map {

inline int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (bWrap) {
        if (iCoord < 0) return iRange + iCoord % iRange;
        if (iCoord >= iRange) return iCoord % iRange;
    }
    return iCoord;
}

} // namespace GameCore::Cache::Map

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore { struct PlotCoord; }

namespace GameCore::Cache::Map {

// XP2 declaration 0x278b120
int CoordRange(int iCoord, int iRange, bool bWrap);
// XP2 declaration 0x278a4a0
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord & kCoord, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);

} // namespace GameCore::Cache::Map
