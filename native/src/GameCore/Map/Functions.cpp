#include "FixedPointT.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/FloatCoord.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/StartingValues.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "Hex/Functions.hpp"

#include <EASTL/vector.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ICore.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "HEXVec.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2a474d0
const GameCore::Map::Instance & GetInstance() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a474e0
const GameCore::Map::Instance & Get() {
    return *Context::Globals::GetMap();
}

// Linux XP2 RVA 0x2a47570
GameCore::Map::Instance & EditInstance() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a47580
GameCore::Map::Instance & Edit() {
    return *Context::Globals::EditMap();
}

// Linux XP2 RVA 0x2a4f700
void UninitializeUtilities() {}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x243bb00
int CoordRange(int iCoord, int iRange, bool bWrap) {
    if (!bWrap) return iCoord;
    // XP2 adds the range even for a negative multiple with a zero remainder.
    if (iCoord < 0) return iCoord % iRange + iRange;
    return iCoord >= iRange ? iCoord % iRange : iCoord;
}

// Linux XP2 RVA 0x2167b50
int WrapCoordDifference(int iDiff, uint uiRange, bool bWrap) {
    if (!bWrap) return iDiff;
    const int half = uiRange / 2;
    if (iDiff > half) return iDiff - uiRange;
    if (iDiff < -half) return iDiff + uiRange;
    return iDiff;
}

} // namespace GameCore::Map


namespace GameCore::Map {

// XP2's terrain class lookup table is process-global and initialized with the
// terrain definitions before map plots ask for their class.
static eastl::vector<GameCore::TerrainClassTypes, eastl::allocator> ms_aTerrainTypeToTerrainClassType;

// Linux XP2 RVA 0x2166e70
GameCore::PlotCoord GetPlotDelta(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b,
                                 int mapWidth, int, bool wrapX, bool) {
    const int wrappedDx = WrapCoordDifference(b.x - a.x, static_cast<uint>(mapWidth), wrapX);
    const int wrappedDY = b.y - a.y;
    const int aX = Hexspace::PlotXToX(a.x, a.y);
    const int bX = Hexspace::PlotXToX(a.x + wrappedDx, a.y + wrappedDY);
    return {WrapCoordDifference(aX - bX, static_cast<uint>(mapWidth), wrapX), -wrappedDY};
}

// Linux XP2 RVA 0x2166f00
float HexMagnitudeSq(const GameCore::PlotCoord& p) {
    const float x = static_cast<float>(p.x) + static_cast<float>(p.y) * 0.5f;
    return 3.0f * x * x + 2.25f * static_cast<float>(p.y) * static_cast<float>(p.y);
}

// Linux XP2 RVA 0x2166f40
float HexDotProduct(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float aX = static_cast<float>(a.x) + static_cast<float>(a.y) * 0.5f;
    const float scaledAX = 3.0f * aX;
    const float bX = static_cast<float>(b.x) + static_cast<float>(b.y) * 0.5f;
    const float dot = scaledAX * bX;
    return dot + 2.25f * static_cast<float>(a.y) * static_cast<float>(b.y);
}

// Linux XP2 RVA 0x26b1030
bool IsAdjacentPlotCoord(const GameCore::PlotCoord& kCoordFrom, const GameCore::PlotCoord& kCoordTo,
                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    const int iXHex = Hexspace::PlotXToX(kCoordFrom.x, kCoordFrom.y);
    for (int iDirection = 0; iDirection <= 5; ++iDirection) {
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

// Linux XP2 RVA 0x2a47510
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47550
const GameCore::Map::IInstance& Get(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return Get();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a474f0
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore* pkParent) {
    if (pkParent->IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a47530
const GameCore::Map::IInstance& GetInstance(const GameCore::Interfaces::ICore& kParent) {
    if (kParent.IsFinalKindOf(0)) return GetInstance();
    return Cache::Map::GetInstance();
}

// Linux XP2 RVA 0x2a4f620
GameCore::TerrainClassTypes GetTerrainClassType(GameCore::TerrainTypes eType) {
    const uint uiIndex = static_cast<uint>(eType);
    if (uiIndex < ms_aTerrainTypeToTerrainClassType.size())
        return ms_aTerrainTypeToTerrainClassType[uiIndex];
    return static_cast<GameCore::TerrainClassTypes>(-1);
}

// Linux XP2 RVA 0x2a4f650
void InitializeUtilities() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Terrain>& kTerrainTypesDef =
        GameCore::Definitions::GetTerrainDefinitions();
    ms_aTerrainTypeToTerrainClassType.resize(kTerrainTypesDef.size());
    for (uint uiIndex = 0; uiIndex < ms_aTerrainTypeToTerrainClassType.size(); ++uiIndex) {
        const GameCore::Definition::Terrain* pTerrainDef = kTerrainTypesDef.At(uiIndex);
        const GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TerrainClass>& kClassDefs =
            pTerrainDef->GetTerrainClasses();
        const uint uiClassDefCount = kClassDefs.GetCount();
        if (uiClassDefCount) {
            const GameCore::Definition::TerrainClass* const pClassDef = kClassDefs.At(0);
            ms_aTerrainTypeToTerrainClassType[uiIndex] = GameCore::Types::GetIndex(
                static_cast<GameCore::TerrainClassTypes>(pClassDef->GetTypeHash()));
        }
    }
}

// Linux XP2 RVA 0x2bbc630
GameCore::PlotCoord GetAdjacentPlotCoord(int iX, int iY, GameCore::DirectionTypes eDirection,
                                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    if (eDirection != static_cast<GameCore::DirectionTypes>(-1)) {
        const int iXHex = Hexspace::PlotXToX(iX, iY);
        const int iXNextHex = iXHex + Hexspace::Direction::X(eDirection);
        const int iYNext = iY + Hexspace::Direction::Y(eDirection);
        const int iXNext = Hexspace::XToPlotX(iXNextHex, iYNext);
        const int iXWrapped = CoordRange(iXNext, iMapWidth, bWrapX);
        const int iYWrapped = CoordRange(iYNext, iMapHeight, bWrapY);
        if (iXWrapped < 0 || iYWrapped >= iMapHeight ||
            iXWrapped >= iMapWidth || iYWrapped < 0) return {};
        return {iXWrapped, iYWrapped};
    }
    const int iXWrapped = CoordRange(iX, iMapWidth, bWrapX);
    const int iYWrapped = CoordRange(iY, iMapHeight, bWrapY);
    if (iXWrapped < 0 || iYWrapped >= iMapHeight ||
        iXWrapped >= iMapWidth || iYWrapped < 0) return {};
    return {iXWrapped, iYWrapped};
}

// Linux XP2 RVA 0x2c48160
GameCore::PlotCoord GetAdjacentPlotCoord(const GameCore::PlotCoord& kCoord,
                                         GameCore::DirectionTypes eDirection,
                                         int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    int iX = kCoord.x;
    int iY = kCoord.y;
    if (eDirection != static_cast<GameCore::DirectionTypes>(-1)) {
        const int iXHex = Hexspace::PlotXToX(iX, iY);
        iX = iXHex + Hexspace::Direction::X(eDirection);
        iY += Hexspace::Direction::Y(eDirection);
        iX = Hexspace::XToPlotX(iX, iY);
    }
    iX = CoordRange(iX, iMapWidth, bWrapX);
    iY = CoordRange(iY, iMapHeight, bWrapY);
    if (iX < 0 || iY >= iMapHeight || iX >= iMapWidth || iY < 0) return {};
    return {iX, iY};
}

// Linux XP2 RVA 0x2c48240
int GetPlotDistance(const GameCore::PlotCoord& kSource, const GameCore::PlotCoord& kDest,
                    int iMapWidth, int iMapHeight, bool bWrapX, bool bWrapY) {
    return GetPlotDistance(kSource.x, kSource.y, kDest.x, kDest.y,
                           iMapWidth, iMapHeight, bWrapX, bWrapY);
}

// Linux XP2 RVA 0x2c48300
int GetPlotDistance(int iX1, int iY1, int iX2, int iY2,
                    int iMapWidth, int, bool bWrapX, bool) {
    const int iXHex1 = Hexspace::PlotXToX(iX1, iY1);
    const int iXHex2 = Hexspace::PlotXToX(iX2, iY2);
    const int iDX = iXHex2 - iXHex1;
    const int iDY = iY2 - iY1;
    int iDistance = Hexspace::Distance(iDX, iDY);
    if (bWrapX) {
        const int iWrappedDistanceL = Hexspace::Distance(iDX - iMapWidth, iDY);
        const int iWrappedDistanceR = Hexspace::Distance(iDX + iMapWidth, iDY);
        int iWrappedDistance = iWrappedDistanceR;
        if (iWrappedDistanceL <= iWrappedDistanceR) iWrappedDistance = iWrappedDistanceL;
        iDistance = iDistance > iWrappedDistance ? iWrappedDistance : iDistance;
    }
    return iDistance;
}

// Linux XP2 RVA 0x2cf07f0
GameCore::PlotCoord operator-(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    return {a.x - b.x, a.y - b.y};
}

// Linux XP2 RVA 0x2cf0bc0
bool VertOrderLeft(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    if (a.x != b.x) return a.x < b.x;
    if (a.y % 2 != b.y % 2) return !(a.y % 2);
    return a.y < b.y;
}

// Linux XP2 RVA 0x2cf0850
int orientation(const FloatCoord& a, const FloatCoord& b, const GameCore::PlotCoord& c) {
    const GameCore::FixedPoint orient =
        (b.x * 2 + b.y - (a.x * 2 + a.y)) * (GameCore::FixedPoint(c.y) - b.y) -
        (GameCore::FixedPoint(2 * c.x + c.y) - (b.x * 2 + b.y)) * (b.y - a.y);
    const GameCore::FixedPoint zero(0.0f);
    return orient == zero ? 0 : (orient < zero ? 1 : 2);
}

// Linux XP2 RVA 0x2cf0a30
int orientation(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b, const FloatCoord& c) {
    const GameCore::FixedPoint orient =
        GameCore::FixedPoint(2 * b.x + b.y - 2 * a.x - a.y) *
            (c.y - GameCore::FixedPoint(b.y)) -
        (c.x * 2 + c.y -
         (GameCore::FixedPoint(2 * b.x) + GameCore::FixedPoint(b.y))) *
            GameCore::FixedPoint(b.y - a.y);
    const GameCore::FixedPoint zero(0.0f);
    return orient == zero ? 0 : (orient < zero ? 1 : 2);
}

// Linux XP2 RVA 0x2cf0c00
GameCore::PlotCoord CoordToPlot(const FloatCoord& coord, FloatCoord& delta, bool findCenter) {
    int baseY = coord.y.Floor();
    int baseX = coord.x.Floor();
    GameCore::FixedPoint deltaX = coord.x - GameCore::FixedPoint(baseX);
    GameCore::FixedPoint deltaY = coord.y - GameCore::FixedPoint(baseY);
    if (findCenter) {
        const int x = deltaX.GetRaw();
        const int y = deltaY.GetRaw();
        const GameCore::FixedPoint lo(0.3333f);
        const GameCore::FixedPoint hi(0.6667f);
        if ((deltaY < lo && deltaX > GameCore::FixedPoint((1.0f - deltaY.AsFloat()) * 0.5f)) ||
            (deltaX >= deltaY && deltaY >= lo && deltaY < hi &&
             deltaY < GameCore::FixedPoint((2.0f - deltaX.AsFloat()) * 0.5f))) {
            ++baseX;
            deltaX -= GameCore::FixedPoint(1.0f);
        } else if ((deltaX < lo && deltaY > GameCore::FixedPoint((1.0f - deltaX.AsFloat()) * 0.5f)) ||
                   (deltaX < deltaY && deltaX >= lo && deltaY >= lo && deltaY < hi &&
                    deltaX < GameCore::FixedPoint((2.0f - deltaY.AsFloat()) * 0.5f))) {
            baseX += baseY % 2;
            ++baseY;
            deltaY -= GameCore::FixedPoint(1.0f);
        } else if (deltaX > GameCore::FixedPoint(0.5f) || deltaY > GameCore::FixedPoint(0.5f)) {
            baseX += baseY % 2 + 1;
            ++baseY;
            deltaX -= GameCore::FixedPoint(1.0f);
            deltaY -= GameCore::FixedPoint(1.0f);
        }
    }
    delta.x = deltaX;
    delta.y = deltaY;
    return {Hexspace::XToPlotX(baseX, baseY), baseY};
}

// Linux XP2 RVA 0x2cf12b0
bool onSegment(const FloatCoord& a, const GameCore::PlotCoord& x, const GameCore::PlotCoord& y) {
    if (a.x.AsFloat() == static_cast<float>(x.x) && a.y.AsFloat() == static_cast<float>(x.y))
        return false;
    if (a.x.AsFloat() == static_cast<float>(y.y) && a.y.AsFloat() == static_cast<float>(y.y))
        return false;
    const FloatCoord first{GameCore::FixedPoint(x.x), GameCore::FixedPoint(x.y)};
    const GameCore::FixedPoint projectedA = a.x * GameCore::FixedPoint(2) + a.y;
    const GameCore::FixedPoint projectedFirst = first.x * GameCore::FixedPoint(2) + first.y;
    const GameCore::FixedPoint projectedSecond =
        GameCore::FixedPoint(y.x) * GameCore::FixedPoint(2) + GameCore::FixedPoint(y.y);
    return projectedA <= std::max(projectedFirst, projectedSecond) &&
           projectedA >= std::min(projectedFirst, projectedSecond) &&
           a.y <= std::max(first.y, GameCore::FixedPoint(y.y)) &&
           a.y >= std::min(first.y, GameCore::FixedPoint(y.y));
}

// Linux XP2 RVA 0x2cf14b0
bool onSegment(const GameCore::PlotCoord& a, const FloatCoord& x, const FloatCoord& y) {
    if (static_cast<float>(a.x) == x.x.AsFloat() && static_cast<float>(a.y) == x.y.AsFloat())
        return false;
    if (static_cast<float>(a.x) == y.y.AsFloat() && static_cast<float>(a.y) == y.y.AsFloat())
        return false;
    const float projectedPoint = static_cast<float>(2 * a.x + a.y);
    const float pointY = static_cast<float>(a.y);
    return projectedPoint <= std::max(x.x * GameCore::FixedPoint(2) + x.y,
                                      y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           projectedPoint >= std::min(x.x * GameCore::FixedPoint(2) + x.y,
                                      y.x * GameCore::FixedPoint(2) + y.y).AsFloat() &&
           pointY <= std::max(x.y, y.y).AsFloat() && pointY >= std::min(x.y, y.y).AsFloat();
}

// Linux XP2 RVA 0x2cf19a0
bool intersects(const FloatCoord& p1, const FloatCoord& p2,
                const GameCore::PlotCoord& q1, const GameCore::PlotCoord& q2) {
    const int orient1 = orientation(p1, p2, q1);
    const int orient2 = orientation(p1, p2, q2);
    const int orient3 = orientation(q1, q2, p1);
    const int orient4 = orientation(q1, q2, p2);
    if (orient3 != orient4 && orient1 != orient2 &&
        (orient1 * orient2) * (orient3 * orient4))
        return true;
    return (!orient1 && onSegment(q1, p1, p2)) || (!orient2 && onSegment(q2, p1, p2)) ||
           (!orient3 && onSegment(p1, q1, q2)) || (!orient4 && onSegment(p2, q1, q2));
}

// Linux XP2 RVA 0x2cf3900
bool IsInCircle(const GameCore::PlotCoord& aIn, const GameCore::PlotCoord& bIn,
                const GameCore::PlotCoord& cIn, const GameCore::PlotCoord& d) {
    const int a11 = 2 * aIn.x + aIn.y - 2 * d.x - d.y;
    const int a12 = 2 * bIn.x + bIn.y - 2 * d.x - d.y;
    const int a13 = 2 * cIn.x + cIn.y - 2 * d.x - d.y;
    const int a21 = aIn.y - d.y;
    const int a22 = bIn.y - d.y;
    const int a23 = cIn.y - d.y;
    float a31 = HexMagnitudeSq(aIn);
    a31 -= HexMagnitudeSq(d);
    float a32 = HexMagnitudeSq(bIn);
    a32 -= HexMagnitudeSq(d);
    float a33 = HexMagnitudeSq(cIn);
    a33 -= HexMagnitudeSq(d);
    return a11 * a22 * a33 + a12 * a23 * a31 + a13 * a21 * a32 -
           a13 * a22 * a31 - a12 * a21 * a33 - a11 * a23 * a32 > 0;
}

// Linux XP2 RVA 0x2cf4330
GameCore::FixedPoint Cross(const FloatCoord& a, const GameCore::PlotCoord& b) {
    const GameCore::FixedPoint two(2);
    return (a.x * two + a.y) * GameCore::FixedPoint(b.y) -
           a.y * GameCore::FixedPoint(static_cast<float>(b.x) * 2.0f + static_cast<float>(b.y));
}

// Linux XP2 RVA 0x2cf4400
GameCore::FixedPoint Cross(const GameCore::PlotCoord& a, const GameCore::PlotCoord& b) {
    const float projectedA = static_cast<float>(a.x) * 2.0f + static_cast<float>(a.y);
    const float bY = static_cast<float>(b.y);
    return GameCore::FixedPoint(projectedA * static_cast<float>(b.y) -
                                static_cast<float>(a.y) * (static_cast<float>(b.x) * 2.0f + bY));
}

// Linux XP2 RVA 0x2cf8cd0
GameCore::PlotCoord HexVecIterate(HEXVec& curPos, const HEXVec& delta) {
    curPos.x += delta.x;
    curPos.y += delta.y;
    curPos.z = -curPos.x - curPos.y;
    HEXVec temp = curPos;
    const HEXVec rounded = Hex::Round(temp);
    return {static_cast<int>(rounded.x), static_cast<int>(rounded.y)};
}

// Linux XP2 RVA 0x2cf9310
GameCore::FixedPoint GetDistToCell(const GameCore::PlotCoord& curCell,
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

// Linux XP2 RVA 0x2cf94b0
GameCore::FixedPoint GetHexDistToCellSq(const GameCore::PlotCoord& curCell,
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

// Linux XP2 RVA 0x2cf9600
GameCore::FixedPoint DistToLineSq(const GameCore::PlotCoord& endA,
                                  const GameCore::PlotCoord& endB,
                                  const FloatCoord& point) {
    const GameCore::FixedPoint deltaX(
        static_cast<float>(endB.x - endA.x) + static_cast<float>(endB.y - endA.y) * 0.5f);
    const GameCore::FixedPoint rawDeltaY(static_cast<float>(endB.y - endA.y));
    const GameCore::FixedPoint pointX = point.x + point.y / GameCore::FixedPoint(2);
    const GameCore::FixedPoint rawPointY = point.y;
    const GameCore::FixedPoint rawNumerator =
        pointX * rawDeltaY - rawPointY * deltaX -
        GameCore::FixedPoint((static_cast<float>(endA.x) +
                              static_cast<float>(endA.y) * 0.5f) * static_cast<float>(endB.y)) +
        GameCore::FixedPoint((static_cast<float>(endB.x) +
                              static_cast<float>(endB.y) * 0.5f) * static_cast<float>(endA.y));
    return rawNumerator * rawNumerator * GameCore::FixedPoint(0.75f) /
        (deltaX * deltaX + rawDeltaY * rawDeltaY * GameCore::FixedPoint(0.75f));
}

} // namespace GameCore::Map

namespace GameCore::Configuration::Player {
extern ::Data::VariantKey Key_StartingPosition;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f1d0
void SetPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer, int iPlot) {
    GameCore::Player::Manager& kManager = GameCore::Player::Manager::GetInstance();
    if (!kManager.IsValidRange(ePlayer)) return;
    const GameCore::Map::Instance& rMap = GetInstance();
    const GameCore::PlotCoord kLocation = rMap.IsPlot(iPlot) ? rMap.GetPlotXY(iPlot) : GameCore::PlotCoord();
    auto& kConfig = GameCore::Context::Globals::EditContext()->EditConfiguration()
        .EditPlayerConfiguration(static_cast<uint>(ePlayer));
    kConfig.SetStartingPosition(kLocation);
    if (kManager.IsValid(ePlayer)) {
        kManager.GetPlayer(ePlayer).EditStartingValues().SetLocation(
            kManager.GetPlayer(ePlayer), kLocation);
    }
    GameCore::Reporting::ConfigurationEvent::Type kType(
        0x6d134254u, GameCore::Configuration::Player::Key_StartingPosition);
    auto& kRootValues = GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues();
    GameCore::Reporting::ConfigurationEvent::Send(kType, ePlayer, kRootValues);
}

// Linux XP2 RVA 0x2d132f0
void ClearPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer) {
    SetPlayerStartPositionConfig(ePlayer, -1);
}

} // namespace GameCore::Map
