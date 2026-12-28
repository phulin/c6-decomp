#pragma once
#include "GameCore/Map/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Map/CoordRange.inl"
#include "GameCore/Map/WrapCoordDifference.inl"
#include "GameCore/Map/FloatCoord.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "Hex/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "HEXVec.inl"
namespace GameCore::Map {
inline GameCore::PlotCoord GetPlotDelta(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b,
                                 int mapWidth, int, bool wrapX, bool) {
    const int wrappedDx = WrapCoordDifference(b.x - a.x, static_cast<uint>(mapWidth), wrapX);
    const int wrappedDY = b.y - a.y;
    const int aX = Hexspace::PlotXToX(a.x, a.y);
    const int bX = Hexspace::PlotXToX(a.x + wrappedDx, a.y + wrappedDY);
    return GameCore::PlotCoord(WrapCoordDifference(aX - bX, static_cast<uint>(mapWidth), wrapX), -wrappedDY);
}
}
namespace GameCore::Map {
inline float HexMagnitudeSq(const GameCore::PlotCoord& p) {
    const float x = static_cast<float>(p.x) + static_cast<float>(p.y) * 0.5f;
    return 3.0f * x * x + 2.25f * static_cast<float>(p.y) * static_cast<float>(p.y);
}
}
namespace GameCore::Map {
inline float HexDotProduct(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float aX = static_cast<float>(a.x) + static_cast<float>(a.y) * 0.5f;
    const float scaledAX = 3.0f * aX;
    const float bX = static_cast<float>(b.x) + static_cast<float>(b.y) * 0.5f;
    const float dot = scaledAX * bX;
    return dot + 2.25f * static_cast<float>(a.y) * static_cast<float>(b.y);
}
}
namespace GameCore::Map {
inline int orientation(const FloatCoord& a, const FloatCoord& b, const GameCore::PlotCoord& c) {
    const GameCore::FixedPoint orient =
        (b.x * 2 + b.y - a.x * 2 - a.y) * (GameCore::FixedPoint(c.y) - b.y) -
        (GameCore::FixedPoint(2 * c.x + c.y) - b.x * 2 - b.y) * (b.y - a.y);
    if (orient == GameCore::FixedPoint(0)) return 0;
    return orient < GameCore::FixedPoint(0) ? 1 : 2;
}
}
namespace GameCore::Map {
inline int orientation(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b, const FloatCoord& c) {
    const GameCore::FixedPoint orient =
        GameCore::FixedPoint(2 * b.x + b.y - 2 * a.x - a.y) *
            (c.y - GameCore::FixedPoint(b.y)) -
        (c.x * 2 + c.y - GameCore::FixedPoint(2 * b.x) - GameCore::FixedPoint(b.y)) *
            GameCore::FixedPoint(b.y - a.y);
    if (orient == GameCore::FixedPoint(0.0f)) return 0;
    return orient < GameCore::FixedPoint(0) ? 1 : 2;
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint Cross(const FloatCoord& a, const GameCore::PlotCoord& b) {
    const GameCore::FixedPoint two(2);
    return (a.x * two + a.y) * GameCore::FixedPoint(b.y) -
           a.y * GameCore::FixedPoint(static_cast<float>(b.x) * 2.0f + static_cast<float>(b.y));
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint Cross(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float projectedA = static_cast<float>(a.x) * 2.0f + static_cast<float>(a.y);
    const float bY = static_cast<float>(b.y);
    return GameCore::FixedPoint(projectedA * static_cast<float>(b.y) -
                                static_cast<float>(a.y) * (static_cast<float>(b.x) * 2.0f + bY));
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord HexVecIterate(HEXVec& curPos, const HEXVec& delta) {
    curPos.x += delta.x;
    curPos.y += delta.y;
    curPos.z = -curPos.x - curPos.y;
    // Math_Hex.h returns the updated vector by value from operator+=.
    {
        const HEXVec updated(curPos);
    }
    const HEXVec temp = Hex::Round(curPos);
    return {static_cast<int>(temp.x), static_cast<int>(temp.y)};
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint GetHexDistToCellSq(const GameCore::PlotCoord& curCell,
                                        const GameCore::PlotCoord& fromCell,
                                        const FloatCoord& fromCellDelta) {
    const GameCore::FixedPoint deltaX = GameCore::FixedPoint(curCell.x - fromCell.x) - fromCellDelta.x;
    const GameCore::FixedPoint deltaY = GameCore::FixedPoint(curCell.y - fromCell.y) - fromCellDelta.y;
    const GameCore::FixedPoint magSq =
        (deltaX + deltaY / GameCore::FixedPoint(2)) *
            (deltaX + deltaY / GameCore::FixedPoint(2)) +
        deltaY * deltaY * GameCore::FixedPoint(0.75f);
    return magSq;
}
}
namespace GameCore::Map {
inline void ClearPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer) {
    SetPlayerStartPositionConfig(ePlayer, -1);
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord operator-(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    return {a.x - b.x, a.y - b.y};
}
}
namespace GameCore::Map {
inline void UninitializeUtilities() {}
}
namespace GameCore::Map {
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
}
namespace GameCore::Map {
inline const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}
}
namespace GameCore::Map {
inline const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}
}
namespace GameCore::Map {
inline const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}
}
namespace GameCore::Map {
inline const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}
}
namespace GameCore::Map {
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
}
namespace GameCore::Map {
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
}
namespace GameCore::Map {
inline bool intersects(const FloatCoord& p1, const FloatCoord& p2,
                const GameCore::PlotCoord& q1, const GameCore::PlotCoord& q2) {
    const int orient1 = orientation(p1, p2, q1);
    const int orient2 = orientation(p1, p2, q2);
    const int orient3 = orientation(q1, q2, p1);
    const int orient4 = orientation(q1, q2, p2);
    if (orient1 * orient2 * orient3 * orient4 != 0 &&
        orient1 != orient2 && orient3 != orient4) return true;
    if (!orient1 && onSegment(q1, p1, p2)) return true;
    if (!orient2 && onSegment(q2, p1, p2)) return true;
    if (!orient3 && onSegment(p1, q1, q2)) return true;
    if (!orient4 && onSegment(p2, q1, q2)) return true;
    return false;
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint GetDistToCell(const GameCore::PlotCoord& curCell,
                                   const GameCore::PlotCoord& fromCell,
                                   const FloatCoord& fromCellDelta) {
    const int curX = Hexspace::PlotXToX(curCell.x, curCell.y);
    const int fromX = Hexspace::PlotXToX(fromCell.x, fromCell.y);
    const GameCore::FixedPoint deltaX = GameCore::FixedPoint(curX - fromX) - fromCellDelta.x;
    const GameCore::FixedPoint deltaY = GameCore::FixedPoint(curCell.y - fromCell.y) - fromCellDelta.y;
    const GameCore::FixedPoint magSq =
        (deltaX + deltaY / GameCore::FixedPoint(2)) *
            (deltaX + deltaY / GameCore::FixedPoint(2)) +
        deltaY * deltaY * GameCore::FixedPoint(0.75f);
    return GameCore::FixedPoint(std::sqrt(magSq.AsFloat()));
}
}
