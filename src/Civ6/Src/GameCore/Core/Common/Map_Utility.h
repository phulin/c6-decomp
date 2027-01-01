#pragma once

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

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Hexspace {

class Direction {
    static int ms_iHexDirectionX[6];
    static int ms_iHexDirectionY[6];
    static GameCore::DirectionTypes ms_eTurnRightDirection[6];
    static GameCore::DirectionTypes ms_eTurnLeftDirection[6];
public:
    // XP2 declaration 0x2c482d0
    static const int * X();
    // XP2 declaration 0x1fe6c50
    static const int X(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2c482e0
    static const int * Y();
    // XP2 declaration 0x1fe6c60
    static const int Y(GameCore::DirectionTypes eDirection);
    static GameCore::DirectionTypes * TurnLeft();
    // XP2 declaration 0x28e12e0
    static GameCore::DirectionTypes TurnLeft(int i);
    static GameCore::DirectionTypes * TurnRight();
    // XP2 declaration 0x28e12c0
    static GameCore::DirectionTypes TurnRight(int i);
    // XP2 declaration 0x2424340
    static GameCore::DirectionTypes TurnAround(int iFacingDirection);
};

} // namespace GameCore::Map::Hexspace

namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
struct HEXVec;

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Map {

// XP2 declaration 0x243bb00
int CoordRange(int iCoord, int iRange, bool bWrap);
// XP2 declaration 0x2c48160
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord & kCoord, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2bbc630
GameCore::PlotCoord GetAdjacentPlotCoord(int iX, int iY, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2166e70
GameCore::PlotCoord GetPlotDelta(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, int mapWidth, int mapHeight, bool wrapX, bool wrapY);
// XP2 declaration 0x2c48240
int GetPlotDistance(const GameCore::PlotCoord & kSource, const GameCore::PlotCoord & kDest, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2c48300
int GetPlotDistance(int iX1, int iY1, int iX2, int iY2, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2a4f620
GameCore::TerrainClassTypes GetTerrainClassType(GameCore::TerrainTypes eType);
// XP2 declaration 0x2166f40
float HexDotProduct(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2166f00
float HexMagnitudeSq(const GameCore::PlotCoord & a);
// XP2 declaration 0x2a4f650
void InitializeUtilities();
// XP2 declaration 0x26b1030
bool IsAdjacentPlotCoord(const GameCore::PlotCoord & kCoordFrom, const GameCore::PlotCoord & kCoordTo, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2a4f700
void UninitializeUtilities();
// XP2 declaration 0x2167b50
int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap);

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

namespace GameCore::Map {

// Linux XP2 RVA 0x243bb00
inline int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (!bWrap) return iCoord;
    // XP2 adds the range even for a negative multiple with a zero remainder.
    if (iCoord < 0) return iCoord % iRange + iRange;
    return iCoord >= iRange ? iCoord % iRange : iCoord;
}

// Linux XP2 RVA 0x2167b50
inline int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap) {
    if (!bWrap) return iDiff;
    const int half = uiRange / 2;
    if (iDiff > half) return iDiff - uiRange;
    if (iDiff < -half) return iDiff + uiRange;
    return iDiff;
}

} // namespace GameCore::Map

#include <cstdlib>

namespace GameCore::Map::Hexspace {

// Linux XP2 RVA 0x2004ef0
inline int Distance(int iDX, int iDY) {
    const int dx = std::abs(iDX);
    const int dy = std::abs(iDY);
    const int sum = dx + dy;
    const int maximum = dx < dy ? dy : dx;
    const bool oppositeSigns = (iDX ^ iDY) < 0;
    return oppositeSigns ? maximum : sum;
}

// Linux XP2 RVA 0x2166b00
inline int PlotXToX(const GameCore::PlotCoord & coord) {
    return PlotXToX(coord.x, coord.y);
}

// Linux XP2 RVA 0x1fe6c30
inline int PlotXToX(int iX, int iY) {
    const int offset = iY >= 0 ? (iY >> 1) : (iY - 1) / 2;
    return iX - offset;
}

// Linux XP2 RVA 0x2cfc410
inline int XToPlotX(const PlotCoord& kCoord) {
    if (kCoord.y < 0) {
        return kCoord.x + (kCoord.y - 1) / 2;
    }
    return kCoord.x + (kCoord.y >> 1);
}

// Linux XP2 RVA 0x1fe6c70
inline int XToPlotX(int iHexspaceX, int iHexspaceY) {
    const int offset = iHexspaceY >= 0 ? (iHexspaceY >> 1) : (iHexspaceY - 1) / 2;
    return iHexspaceX + offset;
}

inline const int* Direction::X() {
    return ms_iHexDirectionX;
}
}
namespace GameCore::Map::Hexspace {
inline const int Direction::X(DirectionTypes eDirection) {
    return ms_iHexDirectionX[static_cast<int>(eDirection)];
}
}
namespace GameCore::Map::Hexspace {
inline const int* Direction::Y() {
    return ms_iHexDirectionY;
}
}
namespace GameCore::Map::Hexspace {
inline const int Direction::Y(DirectionTypes eDirection) {
    return ms_iHexDirectionY[static_cast<int>(eDirection)];
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnRight(int i) {
    if (i >= 0 && i < 6) {
        return ms_eTurnRightDirection[i];
    }
    return DirectionTypes::NO_DIRECTION;
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnLeft(int i) {
    if (i >= 0 && i < 6) {
        return ms_eTurnLeftDirection[i];
    }
    return DirectionTypes::NO_DIRECTION;
}
}
namespace GameCore::Map::Hexspace {
inline DirectionTypes Direction::TurnAround(int iFacingDirection) {
    if (iFacingDirection >= 0 && iFacingDirection < 6) {
        return static_cast<DirectionTypes>((iFacingDirection + 3) % 6);
    }
    return DirectionTypes::NO_DIRECTION;
}
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2c48240
inline int GetPlotDistance(const GameCore::PlotCoord& kSource, const GameCore::PlotCoord& kDest,
                           int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y,
                           iMapWidth, iMapHeight, bWrapX, bWrapY);
}

// Linux XP2 RVA 0x2c48300
inline int GetPlotDistance(int iX1, int iY1, int iX2, int iY2,
                           int iMapWidth, int, bool bWrapX, bool) {
    const int iHexX1 = Hexspace::PlotXToX(iX1, iY1);
    const int iHexX2 = Hexspace::PlotXToX(iX2, iY2);
    const int iDX = iHexX2 - iHexX1;
    const int iDY = iY2 - iY1;
    int iDistance = Hexspace::Distance(iDX, iDY);
    if (bWrapX) {
        const int iWrappedDistanceL = Hexspace::Distance(iDX - iMapWidth, iDY);
        int iWrappedDistanceR = Hexspace::Distance(iDX + iMapWidth, iDY);
        if (iWrappedDistanceL < iWrappedDistanceR) iWrappedDistanceR = iWrappedDistanceL;
        if (iDistance > iWrappedDistanceR) iDistance = iWrappedDistanceR;
    }
    return iDistance;
}

inline GameCore::PlotCoord GetPlotDelta(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b,
                                 int mapWidth, int, bool wrapX, bool) {
    const int wrappedDx = WrapCoordDifference(b.x - a.x, static_cast<uint>(mapWidth), wrapX);
    const int wrappedDY = b.y - a.y;
    const int aX = Hexspace::PlotXToX(a.x, a.y);
    const int bX = Hexspace::PlotXToX(a.x + wrappedDx, a.y + wrappedDY);
    return GameCore::PlotCoord(WrapCoordDifference(aX - bX, static_cast<uint>(mapWidth), wrapX), -wrappedDY);
}

inline float HexMagnitudeSq(const GameCore::PlotCoord& p) {
    const float x = static_cast<float>(p.x) + static_cast<float>(p.y) * 0.5f;
    return 3.0f * x * x + 2.25f * static_cast<float>(p.y) * static_cast<float>(p.y);
}

inline float HexDotProduct(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float aX = static_cast<float>(a.x) + static_cast<float>(a.y) * 0.5f;
    const float scaledAX = 3.0f * aX;
    const float bX = static_cast<float>(b.x) + static_cast<float>(b.y) * 0.5f;
    const float dot = scaledAX * bX;
    return dot + 2.25f * static_cast<float>(a.y) * static_cast<float>(b.y);
}

inline bool IsAdjacentPlotCoord(const GameCore::PlotCoord& kCoordFrom, const GameCore::PlotCoord& kCoordTo,
                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iXHex = Hexspace::PlotXToX(kCoordFrom.x, kCoordFrom.y);
    for (uint iDirection = 0; iDirection <= 5; ++iDirection) {
        const int iXNextHex = iXHex + Hexspace::Direction::X(static_cast<GameCore::DirectionTypes>(iDirection));
        const int iYNext = kCoordFrom.y + Hexspace::Direction::Y(static_cast<GameCore::DirectionTypes>(iDirection));
        const int iXNext = Hexspace::XToPlotX(iXNextHex, iYNext);
        const int iX = CoordRange(iXNext, iMapWidth, bWrapX);
        const int iY = CoordRange(iYNext, iMapHeight, bWrapY);
        const GameCore::PlotCoord kAdjacent =
            (iX >= 0 && iX < iMapWidth && iY >= 0 && iY < iMapHeight)
                ? GameCore::PlotCoord(iX, iY) : GameCore::PlotCoord();
        if (kAdjacent == kCoordTo) return true;
    }
    return false;
}

inline GameCore::PlotCoord GetAdjacentPlotCoord(int iX, int iY, GameCore::DirectionTypes eDirection,
                                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    if (eDirection == static_cast<GameCore::DirectionTypes>(-1)) {
        const int iMapX = CoordRange(iX, iMapWidth, bWrapX);
        const int iMapY = CoordRange(iY, iMapHeight, bWrapY);
        return iMapX >= 0 && iMapX < iMapWidth && iMapY >= 0 && iMapY < iMapHeight
            ? GameCore::PlotCoord(iMapX, iMapY) : GameCore::PlotCoord();
    }
    iX = Hexspace::PlotXToX(iX, iY);
    iX += Hexspace::Direction::X(eDirection);
    iY += Hexspace::Direction::Y(eDirection);
    iX = Hexspace::XToPlotX(iX, iY);
    const int iMapX = CoordRange(iX, iMapWidth, bWrapX);
    const int iMapY = CoordRange(iY, iMapHeight, bWrapY);
    return iMapX >= 0 && iMapX < iMapWidth && iMapY >= 0 && iMapY < iMapHeight
        ? GameCore::PlotCoord(iMapX, iMapY) : GameCore::PlotCoord();
}

inline GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord& kCoord,
                                         GameCore::DirectionTypes eDirection,
                                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iYCoord = kCoord.y;
    if (eDirection == static_cast<GameCore::DirectionTypes>(-1)) {
        const int iMapX = CoordRange(kCoord.x, iMapWidth, bWrapX);
        const int iMapY = CoordRange(iYCoord, iMapHeight, bWrapY);
        return iMapX >= 0 && iMapX < iMapWidth && iMapY >= 0 && iMapY < iMapHeight
            ? GameCore::PlotCoord(iMapX, iMapY) : GameCore::PlotCoord();
    }
    int iX = Hexspace::PlotXToX(kCoord.x, iYCoord);
    iX += Hexspace::Direction::X(eDirection);
    int iY = kCoord.y + Hexspace::Direction::Y(eDirection);
    iX = Hexspace::XToPlotX(iX, iY);
    const int iMapX = CoordRange(iX, iMapWidth, bWrapX);
    const int iMapY = CoordRange(iY, iMapHeight, bWrapY);
    return iMapX >= 0 && iMapX < iMapWidth && iMapY >= 0 && iMapY < iMapHeight
        ? GameCore::PlotCoord(iMapX, iMapY) : GameCore::PlotCoord();
}

// Map_Utility.h:208, inlined in GetPlotCoord.
inline __attribute__((always_inline)) bool IsPlot(int x, int y, int width, int height) {
    return x >= 0 && x < width && y >= 0 && y < height;
}

// Map_Utility.h, inlined in the exported map's GetPlotCoord.
__forceinline __attribute__((always_inline)) PlotCoord GetPlotCoord(
    int x, int y, int width, int height, bool wrapX, bool wrapY) {
    const int mapX = CoordRange(x, width, wrapX);
    const int mapY = CoordRange(y, height, wrapY);
    return IsPlot(mapX, mapY, width, height) ? PlotCoord(mapX, mapY) : PlotCoord();
}

// Map_Utility.h:226, inlined in both XP2 sight queries.
inline __attribute__((always_inline)) PlotCoord GetPlotCoord(
    int x, int y, int dx, int dy, int width, int height, bool wrapX, bool wrapY) {
    x = Hexspace::PlotXToX(x, y) + dx;
    y += dy;
    x = CoordRange(Hexspace::XToPlotX(x, y), width, wrapX);
    y = CoordRange(y, height, wrapY);
    return IsPlot(x, y, width, height) ? PlotCoord(x, y) : PlotCoord();
}

} // namespace GameCore::Map
