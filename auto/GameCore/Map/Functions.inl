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
