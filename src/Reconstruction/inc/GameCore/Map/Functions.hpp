#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class ICore; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map { class Instance; }
namespace GameCore { struct PlotCoord; }
struct HEXVec;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

// XP2 declaration 0x2d132f0
void ClearPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer);
// XP2 declaration 0x243bb00
int CoordRange(int iCoord, int iRange, bool bWrap);
// XP2 declaration 0x2cf0c00
GameCore::PlotCoord CoordToPlot(const GameCore::Map::FloatCoord & coord, GameCore::Map::FloatCoord & delta, bool findCenter);
// XP2 declaration 0x2cf4330
GameCore::FixedPoint Cross(const GameCore::Map::FloatCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf4400
GameCore::FixedPoint Cross(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf9600
GameCore::FixedPoint DistToLineSq(const GameCore::PlotCoord & endA, const GameCore::PlotCoord & endB, const GameCore::Map::FloatCoord & point);
// XP2 declaration 0x2a47580
GameCore::Map::Instance & Edit();
// XP2 declaration 0x2a47570
GameCore::Map::Instance & EditInstance();
// XP2 declaration 0x2a47510
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47550
const GameCore::Map::IInstance & Get(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a474e0
const GameCore::Map::Instance & Get();
// XP2 declaration 0x2c48160
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord & kCoord, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2bbc630
GameCore::PlotCoord GetAdjacentPlotCoord(int iX, int iY, GameCore::DirectionTypes eDirection, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2cf9310
GameCore::FixedPoint GetDistToCell(const GameCore::PlotCoord & curCell, const GameCore::PlotCoord & fromCell, const GameCore::Map::FloatCoord & fromCellDelta);
// XP2 declaration 0x2cf94b0
GameCore::FixedPoint GetHexDistToCellSq(const GameCore::PlotCoord & curCell, const GameCore::PlotCoord & fromCell, const GameCore::Map::FloatCoord & fromCellDelta);
// XP2 declaration 0x2a474f0
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore * pkParent);
// XP2 declaration 0x2a47530
const GameCore::Map::IInstance & GetInstance(const GameCore::Interfaces::ICore & kParent);
// XP2 declaration 0x2a474d0
const GameCore::Map::Instance & GetInstance();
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
// XP2 declaration 0x2cf8cd0
GameCore::PlotCoord HexVecIterate(HEXVec & curPos, const HEXVec & delta);
// XP2 declaration 0x2a4f650
void InitializeUtilities();
// XP2 declaration 0x26b1030
bool IsAdjacentPlotCoord(const GameCore::PlotCoord & kCoordFrom, const GameCore::PlotCoord & kCoordTo, int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY);
// XP2 declaration 0x2cf3900
bool IsInCircle(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, const GameCore::PlotCoord & c, const GameCore::PlotCoord & d);
// XP2 declaration 0x2d0f1d0
void SetPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer, int iPlot);
// XP2 declaration 0x2a4f700
void UninitializeUtilities();
// XP2 declaration 0x2cf0bc0
bool VertOrderLeft(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2167b50
int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap);
// XP2 declaration 0x2cf19a0
bool intersects(const GameCore::Map::FloatCoord & p1, const GameCore::Map::FloatCoord & p2, const GameCore::PlotCoord & q1, const GameCore::PlotCoord & q2);
// XP2 declaration 0x2cf12b0
bool onSegment(const GameCore::Map::FloatCoord & a, const GameCore::PlotCoord & x, const GameCore::PlotCoord & y);
// XP2 declaration 0x2cf14b0
bool onSegment(const GameCore::PlotCoord & a, const GameCore::Map::FloatCoord & x, const GameCore::Map::FloatCoord & y);
// XP2 declaration 0x2cf07f0
GameCore::PlotCoord operator-(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b);
// XP2 declaration 0x2cf0850
int orientation(const GameCore::Map::FloatCoord & a, const GameCore::Map::FloatCoord & b, const GameCore::PlotCoord & c);
// XP2 declaration 0x2cf0a30
int orientation(const GameCore::PlotCoord & a, const GameCore::PlotCoord & b, const GameCore::Map::FloatCoord & c);

} // namespace GameCore::Map
