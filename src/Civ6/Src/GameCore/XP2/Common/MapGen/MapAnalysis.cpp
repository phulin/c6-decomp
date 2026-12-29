#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"

#include <algorithm>
#include <cmath>
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "au/GameCore/Map/MapAnalysis.cpp.h"

// Linux XP2 RVA 0x2cf55b0
void GameCore::Map::MapAnalysis::Initialize() {
    this->m_isInitialized = true;
}

namespace GameCore::Map {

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
           a11 * a32 * a23 - a12 * a33 * a21 - a13 * a31 * a22 > 0;
}

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() : m_isInitialized(false) {}

} // namespace GameCore::Map

namespace GameCore::Map {
static CircumCircleFuncPtr CircumCircleFunc;

static bool CircumCircleStd(const GameCore::PlotCoord& a,
                            const GameCore::PlotCoord& b,
                            const GameCore::PlotCoord& c,
                            GameCore::Map::FloatCoord& out,
                            GameCore::FixedPoint& radius) {
    const float SQRT_3 = 1.5f;
    GameCore::FixedPoint a11(GameCore::Map::HexMagnitudeSq(a));
    GameCore::FixedPoint a12(GameCore::Map::HexMagnitudeSq(b));
    GameCore::FixedPoint a13(GameCore::Map::HexMagnitudeSq(c));
    GameCore::FixedPoint a21(a.y * SQRT_3);
    GameCore::FixedPoint a22(b.y * SQRT_3);
    GameCore::FixedPoint a23(c.y * SQRT_3);
    GameCore::FixedPoint PosX =
        (a11 * a22 - a11 * a23 + a12 * a23 - a12 * a21 + a13 * a21 - a13 * a22) * 0.5f;

    GameCore::FixedPoint b11(a.x + a.y * 0.5f);
    GameCore::FixedPoint b12(b.x + b.y * 0.5f);
    GameCore::FixedPoint b13(c.x + c.y * 0.5f);
    GameCore::FixedPoint b21(a11);
    GameCore::FixedPoint b22(a12);
    GameCore::FixedPoint b23(a13);
    GameCore::FixedPoint PosY =
        (b11 * b22 - b11 * b23 + b12 * b23 - b12 * b21 + b13 * b21 - b13 * b22) * 0.5f;

    GameCore::FixedPoint c11(b11);
    GameCore::FixedPoint c12(b12);
    GameCore::FixedPoint c13(b13);
    GameCore::FixedPoint c21(a21);
    GameCore::FixedPoint c22(a22);
    GameCore::FixedPoint c23(a23);
    GameCore::FixedPoint A =
        c11 * c22 - c11 * c23 + c12 * c23 - c12 * c21 + c13 * c21 - c13 * c22;
    if (A == GameCore::FixedPoint(0.0f)) return false;
    PosX /= A;
    PosY /= A;

    GameCore::FixedPoint c31(a11);
    GameCore::FixedPoint c32(a12);
    GameCore::FixedPoint c33(a13);
    GameCore::FixedPoint B(
        c11.AsFloat() * (c22 * c33 - c23 * c32).AsFloat() +
        c12.AsFloat() * (c23 * c31 - c21 * c33).AsFloat() +
        c13.AsFloat() * (c21 * c32 - c22 * c31).AsFloat());
    GameCore::FixedPoint magnitude =
        B / A + (PosX * PosX / 3.0f + PosY * PosY);
    if (magnitude < GameCore::FixedPoint(0.0f)) {
        const GameCore::PlotCoord sideA{b - a};
        const GameCore::PlotCoord sideB{c - b};
        const GameCore::PlotCoord sideC{a - c};
        GameCore::FixedPoint magA(std::sqrt(GameCore::Map::HexMagnitudeSq(sideA)));
        GameCore::FixedPoint magB(std::sqrt(GameCore::Map::HexMagnitudeSq(sideB)));
        GameCore::FixedPoint magC(std::sqrt(GameCore::Map::HexMagnitudeSq(sideC)));
        GameCore::FixedPoint bCrossC(
            ((sideB.x + sideB.y * 0.5f) * sideC.y -
             (sideC.x + sideC.y * 0.5f) * sideB.y) * 2.5980761f);
        GameCore::FixedPoint sinA = bCrossC / (magB * magC);
        if (sinA != GameCore::FixedPoint(0.0f))
            radius = magA / (sinA * GameCore::FixedPoint(2));
        else
            return false;
    } else {
        radius = std::sqrt(magnitude.AsFloat());
    }
    out.y = PosY * 2 / 3;
    out.x = (PosX - PosY) / 3;
    return true;
}

static bool CircumCircleRanged(const GameCore::PlotCoord& inputA,
                               const GameCore::PlotCoord& inputB,
                               const GameCore::PlotCoord& inputC,
                               GameCore::Map::FloatCoord& out,
                               GameCore::FixedPoint& radius) {
    int minX = inputB.x;
    if (inputA.x <= inputB.x) minX = inputA.x;
    if (minX > inputC.x) minX = inputC.x;
    int minY = inputA.y <= inputB.y ? inputA.y : inputB.y;
    if (minY > inputC.y) minY = inputC.y;
    const GameCore::PlotCoord a(inputA.x - minX, inputA.y - minY);
    const GameCore::PlotCoord b(inputB.x - minX, inputB.y - minY);
    const GameCore::PlotCoord c(inputC.x - minX, inputC.y - minY);
    const float SQRT_3 = 1.5f;
    GameCore::FixedPoint a11(GameCore::Map::HexMagnitudeSq(a));
    GameCore::FixedPoint a12(GameCore::Map::HexMagnitudeSq(b));
    GameCore::FixedPoint a13(GameCore::Map::HexMagnitudeSq(c));
    GameCore::FixedPoint a21(a.y * SQRT_3);
    GameCore::FixedPoint a22(b.y * SQRT_3);
    GameCore::FixedPoint a23(c.y * SQRT_3);
    GameCore::FixedPoint PosX =
        (a11 * a22 - a11 * a23 + a12 * a23 - a12 * a21 + a13 * a21 - a13 * a22) * 0.5f;

    GameCore::FixedPoint b11(a.x + a.y * 0.5f);
    GameCore::FixedPoint b12(b.x + b.y * 0.5f);
    GameCore::FixedPoint b13(c.x + c.y * 0.5f);
    GameCore::FixedPoint b21(a11);
    GameCore::FixedPoint b22(a12);
    GameCore::FixedPoint b23(a13);
    GameCore::FixedPoint PosY =
        (b11 * b22 - b11 * b23 + b12 * b23 - b12 * b21 + b13 * b21 - b13 * b22) * 0.5f;

    GameCore::FixedPoint c11(b11);
    GameCore::FixedPoint c12(b12);
    GameCore::FixedPoint c13(b13);
    GameCore::FixedPoint c21(a21);
    GameCore::FixedPoint c22(a22);
    GameCore::FixedPoint c23(a23);
    GameCore::FixedPoint A =
        c11 * c22 - c11 * c23 + c12 * c23 - c12 * c21 + c13 * c21 - c13 * c22;
    if (A == GameCore::FixedPoint(0.0f)) return false;
    PosX /= A;
    PosY /= A;

    GameCore::FixedPoint c31(a11);
    GameCore::FixedPoint c32(a12);
    GameCore::FixedPoint c33(a13);
    GameCore::FixedPoint B(
        c11.AsFloat() * (c22 * c33 - c23 * c32).AsFloat() +
        c12.AsFloat() * (c23 * c31 - c21 * c33).AsFloat() +
        c13.AsFloat() * (c21 * c32 - c22 * c31).AsFloat());
    GameCore::FixedPoint magnitude =
        B / A + (PosX * PosX / 3.0f + PosY * PosY);
    if (magnitude < GameCore::FixedPoint(0.0f)) {
        const GameCore::PlotCoord sideA{b - a};
        const GameCore::PlotCoord sideB{c - b};
        const GameCore::PlotCoord sideC{a - c};
        GameCore::FixedPoint magA(std::sqrt(GameCore::Map::HexMagnitudeSq(sideA)));
        GameCore::FixedPoint magB(std::sqrt(GameCore::Map::HexMagnitudeSq(sideB)));
        GameCore::FixedPoint magC(std::sqrt(GameCore::Map::HexMagnitudeSq(sideC)));
        GameCore::FixedPoint bCrossC(
            ((sideB.x + sideB.y * 0.5f) * sideC.y -
             (sideC.x + sideC.y * 0.5f) * sideB.y) * 2.5980761f);
        GameCore::FixedPoint sinA = bCrossC / (magB * magC);
        if (sinA != GameCore::FixedPoint(0.0f))
            radius = magA / (sinA * GameCore::FixedPoint(2));
        else
            return false;
    } else {
        radius = std::sqrt(magnitude.AsFloat());
    }
    out.y = PosY * 2 / 3;
    out.x = (PosX - PosY) / 3;
    out.x += GameCore::FixedPoint(minX);
    out.y += GameCore::FixedPoint(minY);
    return true;
}
// Linux XP2 RVA 0x2cf0810
int MapAnalysis::orientation(const GameCore::PlotCoord& a,
                             const GameCore::PlotCoord& b,
                             const GameCore::PlotCoord& c) {
    int firstX = b.y + b.x * 2;
    firstX -= a.x * 2;
    firstX -= a.y;
    const int firstY = c.y - b.y;
    int secondX = c.y - (b.y + b.x * 2);
    secondX += c.x * 2;
    const int secondY = b.y - a.y;
    const int cross = firstY * firstX - secondY * secondX;
    return cross == 0 ? 0 : cross < 0 ? 1 : 2;
}

// Linux XP2 RVA 0x2cf1230
bool MapAnalysis::onSegment(const GameCore::PlotCoord& a,
                            const GameCore::PlotCoord& x,
                            const GameCore::PlotCoord& y) {
    if (a == x) return false;
    if (a == y) return false;
    const int projectedX = x.x * 2 + x.y;
    const int projectedY = y.x * 2 + y.y;
    const int projected = a.y + a.x * 2;
    return projected <= (projectedX > projectedY ? projectedX : projectedY) &&
        projected >= (projectedX < projectedY ? projectedX : projectedY) &&
        a.y <= (x.y > y.y ? x.y : y.y) &&
        a.y >= (x.y < y.y ? x.y : y.y) ? true : false;
}

// Linux XP2 RVA 0x2cf1890
bool MapAnalysis::intersects(const GameCore::PlotCoord& p1,
                             const GameCore::PlotCoord& p2,
                             const GameCore::PlotCoord& q1,
                             const GameCore::PlotCoord& q2) {
    const int orient1 = orientation(p1, p2, q1);
    const int orient2 = orientation(p1, p2, q2);
    const int orient3 = orientation(q1, q2, p1);
    const int orient4 = orientation(q1, q2, p2);
    if (orient1 * orient2 * orient3 * orient4 && orient1 != orient2 && orient3 != orient4)
        return true;

    if (orient1 == 0 && onSegment(q1, p1, p2)) return true;
    if (orient2 == 0 && onSegment(q2, p1, p2)) return true;
    if (orient3 == 0 && onSegment(p1, q1, q2)) return true;
    if (orient4 == 0 && onSegment(p2, q1, q2)) return true;
    return false;
}

// Linux XP2 RVA 0x2cf53a0
MapAnalysis::ChokePointLine::ChokePointLine(const GameCore::Map::Plot::Instance& endA,
                                            const GameCore::Map::Plot::Instance& endB,
                                            GameCore::IDType area,
                                            GameCore::IDType landmass)
    : EndPointA(endA.GetLocation()), EndPointB(endB.GetLocation()), AreaId(area),
      LandmassId(landmass), EndPointA_AreaId(endA.GetArea()->GetID()),
      EndPointB_AreaId(endB.GetArea()->GetID()), ChokepointID(GameCore::IDType(-1)),
      IsInChain(false) {}

// Linux XP2 RVA 0x2cf7a30
void MapAnalysis::LogRegions() {
    Context::Globals::GetLogging()->SetLogFileName(0x94ee4ab3u, L"AI_ChokePoint.csv", 0, "Region, Vert, Vert, Vert");
    Context::Globals::GetLogging()->SetTypeEnabled(0x94ee4ab3u, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3u);
    if (!log) return;
    for (uint i = 0; i < m_regions.size(); ++i) {
        log->Message("%d", i);
        m_regions[i].LogRegion();
    }
}

// Linux XP2 RVA 0x2d00690
bool MapAnalysis::ChokePointLine::operator==(const ChokePointLine& rhs) const {
    return rhs.EndPointA == EndPointA && rhs.EndPointB == EndPointB;
}

// Linux XP2 RVA 0x2cf5410
bool MapAnalysis::ChokePointChain::InChain(const ChokePointLine* line) const {
    for (const auto& chain : ChokePointChains) {
        auto it = chain.begin();
        const auto itEnd = chain.end();
        for (; it != itEnd && *it != line; ++it) {}
        if (it != chain.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf5610
void MapAnalysis::AnalyzeWholeMap() {
    m_chokePoints.clear();
    m_verts.clear();
    m_regions.clear();
    m_graph.clear();

    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    if (!map) return;
    if (map->GetGridWidth() > 106 || map->GetGridHeight() > 66)
        CircumCircleFunc = CircumCircleRanged;
    else
        CircumCircleFunc = CircumCircleStd;

    MakeAndSortVerts();
    MakeRegions();
    MergeRegions();
    if (m_regions.size() != 1) return;
    PruneInterior();
    MakeDualGraph();
    IdentifyChokePoints();
}

// Linux XP2 RVA 0x2cf6d00
void MapAnalysis::MakeAndSortVerts() {
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    const int plotCount = map->GetPlotCount();
    m_verts.reserve(plotCount);
    for (int i = 0; i < plotCount; ++i) {
        const GameCore::Map::Plot::Instance* plot = map->GetPlotUnchecked(i);
        if (plot->IsImpassable() || plot->IsWater()) m_verts.push_back(plot->GetLocation());
    }
    std::stable_sort(m_verts.begin(), m_verts.end(), GameCore::Map::VertOrderLeft);
    for (auto& vert : m_verts) vert.x = GameCore::Map::Hexspace::PlotXToX(vert);
}

// Linux XP2 RVA 0x2cf78f0
void MapAnalysis::MergeRegionSinglePass(eastl::vector<GameCore::Map::MergeRegion, eastl::allocator>& scratchSpace) {
    scratchSpace.clear();
    auto& regions = m_regions;
    scratchSpace.reserve(regions.size() / 2 + 1);
    for (uint i = 0; i < regions.size(); i += 2) {
        if (i < regions.size() - 1) {
            scratchSpace.push_back(GameCore::Map::MergeRegion(m_verts, regions[i], regions[i + 1]));
        } else {
            scratchSpace.push_back(std::move(regions[i]));
        }
    }
    if (scratchSpace.size() == 1) scratchSpace.set_capacity(1);
    eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> previous(std::move(regions));
    regions = std::move(scratchSpace);
    scratchSpace = std::move(previous);
}

// Linux XP2 RVA 0x2cf6f80
void MapAnalysis::MergeRegions() {
    eastl::vector<GameCore::Map::MergeRegion, eastl::allocator> scratchSpace;
    while (m_regions.size() > 1) MergeRegionSinglePass(scratchSpace);
    LogRegions();
}

// Linux XP2 RVA 0x2cf7020
void MapAnalysis::MakeDualGraph() {
    m_regions[0].CreateDualGraph(m_graph);
    PruneOrphans();
    SetRadii();

    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3);
    if (log) {
        log->Message("Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    while (PruneLeaves()) {}
    while (PruneSmallRegions()) {}
    if (log) {
        log->Message("Pruned Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    MarkRegions();
    FindChokePoints();
    if (log) {
        log->Message("Marked Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    CleanGraph();
    if (log) {
        log->Message("Cleaned Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
    // XP2 skips the merge loop when the graph log is unavailable.
    if (log) {
        log->Message("Merging cells");
        while (MergeGraphRegions(log)) {
            for (auto& cell : m_graph) cell.Log(log);
        }
    }
    if (log) {
        log->Message("Final Voronoi Graph");
        for (auto& cell : m_graph) cell.Log(log);
    }
}

// Linux XP2 RVA 0x2cf7b60
void MapAnalysis::SetRadii() {
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    for (auto& cell : m_graph) {
        GameCore::Map::FloatCoord offset;
        const GameCore::PlotCoord center = GameCore::Map::CoordToPlot(cell.Center(), offset, true);
        for (int i = 0; i <= cell.Radius().AsInt(); ++i) {
            for (int j = 0; j <= cell.Radius().AsInt(); ++j) {
                const int range = cell.Radius().Ceil();
                const GameCore::Map::Plot::Instance* plot =
                    map->GetPlotFromDeltaWithRangeCheck(center, i, j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, i, -j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, -i, j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, -i, -j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
            }
        }
    }
}

// Linux XP2 RVA 0x2cf72f0
void MapAnalysis::IdentifyChokePoints() {
    GameCore::Interfaces::ILogFile1* log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x94ee4ab3);
    if (log) log->Message("Choke Points");
    for (auto& cell : m_graph) {
        if (!cell.IsChokePoint()) continue;
        GameCore::PlotCoord endA;
        GameCore::PlotCoord endB;
        GameCore::PlotCoord endC;
        const uint tri = m_regions[0].FindTriangleContainingPoint(cell.Center(), endA, endB);
        if (!m_regions[0].GetVerts(tri, endA, endB, endC)) continue;

        int smallestSideLength = -1;
        GameCore::PlotCoord endpointA;
        GameCore::PlotCoord endpointB;
        GameCore::Map::FloatCoord zero(0.0f, 0.0f);
        for (uint i = 0; i < cell.m_chokePointCells.size(); i += 2) {
            for (uint j = 0; j < 2; ++j) {
                const GameCore::Map::FloatCoord& connectionCenter =
                    m_graph[cell.m_chokePointCells[i + j]].Center();
                if (GameCore::Map::intersects(cell.Center(), connectionCenter, endA, endB)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endA, endB, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endA;
                        endpointB = endB;
                    }
                } else if (GameCore::Map::intersects(cell.Center(), connectionCenter, endB, endC)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endB, endC, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endB;
                        endpointB = endC;
                    }
                } else if (GameCore::Map::intersects(cell.Center(), connectionCenter, endC, endA)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endC, endA, zero).AsInt();
                    if (sideLength >= 2 && (smallestSideLength < 0 || sideLength < smallestSideLength)) {
                        smallestSideLength = sideLength;
                        endpointA = endC;
                        endpointB = endA;
                    }
                }
                if (!(cell.IsRegion() && connectionCenter == cell.Center()) && smallestSideLength >= 0) continue;

                GameCore::FixedPoint bestDist(-1);
                GameCore::FixedPoint sideDist = GameCore::Map::DistToLineSq(endA, endB, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endA;
                    endpointB = endB;
                }
                sideDist = GameCore::Map::DistToLineSq(endB, endC, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endB;
                    endpointB = endC;
                }
                sideDist = GameCore::Map::DistToLineSq(endC, endA, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    bestDist = sideDist;
                    endpointA = endC;
                    endpointB = endA;
                }
                smallestSideLength = bestDist.AsInt();
            }
            if (smallestSideLength >= 0) MarkMapCells(endpointA, endpointB, log, cell.Center(), tri);
        }
    }
}

// Linux XP2 RVA 0x2cf9850
bool MapAnalysis::MergeCells(int removeRegion, int mergeRegion, int chokePoint) {
    for (const int link : m_graph[removeRegion].m_linkedCells) {
        if (link == chokePoint || link == mergeRegion) continue;
        m_graph[mergeRegion].LinkTo(link);
        m_graph[link].LinkTo(mergeRegion);
    }
    for (auto& cell : m_graph) cell.ChangeChokePoint(removeRegion, mergeRegion);
    RemoveGraphCell(removeRegion);
    if (removeRegion == chokePoint) return true;
    if (removeRegion < chokePoint) --chokePoint;
    if (!m_graph[chokePoint].m_chokePointCells.size()) {
        RemoveGraphCell(chokePoint);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2cf87b0
bool MapAnalysis::MergeGraphRegions(GameCore::Interfaces::ILogFile1* log) {
    int biggestUnprunedChokePoint = -1;
    GameCore::FixedPoint chokePointRadius(0);
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].IsChokePoint()) continue;
        if (m_graph[i].HasBeenPruned()) continue;
        if (biggestUnprunedChokePoint < 0 || m_graph[i].Radius() > chokePointRadius) {
            biggestUnprunedChokePoint = i;
            chokePointRadius = m_graph[i].Radius();
        }
    }
    if (biggestUnprunedChokePoint < 0) return false;

    m_graph[biggestUnprunedChokePoint].MarkPruned();
    if (log && log->IsEnabled()) log->Message("Choke point %d", biggestUnprunedChokePoint);
    for (uint i = 0; i < m_graph[biggestUnprunedChokePoint].m_chokePointCells.size(); i += 2) {
        const int regionA = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i];
        const int regionB = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i + 1];
        const GameCore::FixedPoint regionARadius = m_graph[regionA].Radius();
        const GameCore::FixedPoint regionBRadius = m_graph[regionB].Radius();
        if (m_graph[regionA].IsChokePoint() && regionARadius > chokePointRadius) {
            continue;
        }
        if (m_graph[regionB].IsChokePoint() && regionBRadius > chokePointRadius) {
            continue;
        }
        if (regionA == biggestUnprunedChokePoint) {
            if (chokePointRadius < regionBRadius *
                    GameCore::FixedPoint(regionBRadius < regionARadius ? 0.9f : 0.85f)) {
                continue;
            }
        } else if (regionB == biggestUnprunedChokePoint) {
            if (chokePointRadius < regionARadius *
                    GameCore::FixedPoint(regionARadius < regionBRadius ? 0.9f : 0.85f)) {
                continue;
            }
        } else if (chokePointRadius < (regionARadius < regionBRadius ? regionARadius : regionBRadius) * GameCore::FixedPoint(0.9f) &&
                   chokePointRadius < (regionARadius > regionBRadius ? regionARadius : regionBRadius) * GameCore::FixedPoint(0.85f)) {
            continue;
        }

        const int regionAOrder = m_graph[regionA].Order();
        const int regionBOrder = m_graph[regionB].Order();
        (void)regionAOrder;
        (void)regionBOrder;
        bool removedChokePoint;
        if (regionARadius < regionBRadius) {
            if (log && log->IsEnabled()) log->Message("Merging %d into %d", regionA, regionB);
            removedChokePoint = MergeCells(regionA, regionB, biggestUnprunedChokePoint);
            if (regionA < biggestUnprunedChokePoint) --biggestUnprunedChokePoint;
        } else {
            if (log && log->IsEnabled()) log->Message("Merging %d into %d", regionB, regionA);
            removedChokePoint = MergeCells(regionB, regionA, biggestUnprunedChokePoint);
            if (regionB < biggestUnprunedChokePoint) --biggestUnprunedChokePoint;
        }
        if (removedChokePoint) break;
        // The next pair moves into this slot when the merged pair is removed.
        i -= 2;
    }
    return true;
}

// Linux XP2 RVA 0x2cf8d40
void MapAnalysis::MarkMapCells(const GameCore::PlotCoord& a,
                               const GameCore::PlotCoord& b,
                               GameCore::Interfaces::ILogFile1* log,
                               const GameCore::Map::FloatCoord& center,
                               uint tri) {
    String::BasicA chokeCells;
    String::BasicA logMessage;
    String::Buffer<128, String::ASCII> temp;
    chokeCells.Empty();

    GameCore::PlotCoord start = a;
    GameCore::PlotCoord end = b;
    if (a.x > b.x || (a.x == b.x && a.y > b.y)) {
        start = b;
        end = a;
    }
    const GameCore::PlotCoord delta = end - start;
    HEXVec curPos(static_cast<float>(start.x), static_cast<float>(start.y));
    HEXVec hexDelta(static_cast<float>(delta.x), static_cast<float>(delta.y));
    // IdentifyChokePoints passes two distinct vertices of a triangle.
    const int dx = std::abs(delta.x);
    const int dy = std::abs(delta.y);
    const int dz = std::abs(delta.x + delta.y);
    const int dyz = dy > dz ? dy : dz;
    const int steps = dx > dyz ? dx : dyz;
    hexDelta /= static_cast<float>(steps);

    GameCore::IDType chokedArea = GameCore::IDType(-1);
    GameCore::IDType chokedLandmass = GameCore::IDType(-1);
    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    start.x = GameCore::Map::Hexspace::XToPlotX(start);
    end.x = GameCore::Map::Hexspace::XToPlotX(end);
    bool goodChokePointLine = true;
    for (int i = 0; i < steps; ++i) {
        GameCore::PlotCoord cur = GameCore::Map::HexVecIterate(curPos, hexDelta);
        temp.Format("%d:%d,", GameCore::Map::Hexspace::XToPlotX(cur.x, cur.y), cur.y);
        chokeCells.Append(temp);

        GameCore::PlotCoord chokeCell(GameCore::Map::Hexspace::XToPlotX(cur.x, cur.y), cur.y);
        if (chokeCell != start && chokeCell != end) {
            const GameCore::IDType area = map->GetPlotUnchecked(chokeCell)->GetArea()->GetID();
            if (chokedArea == GameCore::IDType(-1)) {
                chokedArea = area;
                chokedLandmass = map->GetPlotUnchecked(chokeCell)->GetLandmass()->GetID();
            } else if (chokedArea != area) {
                goodChokePointLine = false;
            }
        }
        if (std::find(m_chokePoints.begin(), m_chokePoints.end(), chokeCell) == m_chokePoints.end()) {
            m_chokePoints.push_back(chokeCell);
        }
    }

    if (goodChokePointLine) {
        const GameCore::PlotCoord endpointA(GameCore::Map::Hexspace::XToPlotX(a), a.y);
        const GameCore::PlotCoord endpointB(GameCore::Map::Hexspace::XToPlotX(b), b.y);
        const GameCore::Map::Plot::Instance* pEndA = map->GetPlotUnchecked(endpointA);
        const GameCore::Map::Plot::Instance* pEndB = map->GetPlotUnchecked(endpointB);
        ChokePointLine chokeLine(*pEndA, *pEndB, chokedArea, chokedLandmass);
        if (std::find(m_storedChokePoints.begin(), m_storedChokePoints.end(), chokeLine) == m_storedChokePoints.end()) {
            m_storedChokePoints.push_back(chokeLine);
        }
    }

    if (log && log->IsEnabled()) {
        logMessage.Format(", %3.2f:%3.2f, Tri: %d, %d:%d, %d:%d",
                          center.x.AsFloat(), center.y.AsFloat(), tri,
                          GameCore::Map::Hexspace::XToPlotX(a.x, a.y), a.y,
                          GameCore::Map::Hexspace::XToPlotX(b.x, b.y), b.y);
        log->Message("%s, %s", logMessage.c_str(), chokeCells.c_str());
    }
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf55c0
void MapAnalysis::Uninitialize() {
    m_isInitialized = false;
    m_verts.clear();
    m_regions.clear();
    m_chokePoints.clear();
    m_storedChokePoints.clear();
    m_chokePointChains.clear();
    m_graph.clear();
}

// Linux XP2 RVA 0x2cf99a0
void MapAnalysis::RemoveGraphCell(int i) {
    for (auto& cell : m_graph) cell.RemoveLink(i);
    m_graph.erase(m_graph.begin() + i);
}

// Linux XP2 RVA 0x2cf7b00
void MapAnalysis::PruneOrphans() {
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].Order()) {
            RemoveGraphCell(i);
            --i;
        }
    }
}

// Linux XP2 RVA 0x2cf8740
void MapAnalysis::CleanGraph() {
    for (uint i = 0; i < m_graph.size(); ++i) {
        if (!m_graph[i].IsRegion() && !m_graph[i].IsChokePoint()) {
            RemoveGraphCell(i);
            --i;
        }
    }
}

// Linux XP2 RVA 0x2cf6e50
void MapAnalysis::MakeRegions() {
    const uint extra = m_verts.size() % 3;
    const uint reserveSize = m_verts.size() / 3 + (extra != 0);
    m_regions.reserve(reserveSize);
    for (uint i = 0; i < m_verts.size();) {
        if (extra == 1 && i == 0) goto pair;
        if (i + 3 > m_verts.size() && extra) goto pair;
        m_regions.push_back(MergeRegion(m_verts, i, i + 1, int(i + 2)));
        i += 3;
        goto next;
    pair:
        m_regions.push_back(MergeRegion(m_verts, i, i + 1, -1));
        i += 2;
    next:;
    }
}

// Linux XP2 RVA 0x2cf7ec0
bool MapAnalysis::PruneLeaves() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        if (m_graph[i].Order() == 1 &&
            m_graph[i].Radius() < m_graph[m_graph[i].GetLink(0)].Radius()) {
            RemoveGraphCell(i);
            changed = true;
            --i;
        }
        ++i;
    }
    return changed;
}

// Linux XP2 RVA 0x2cf7fb0
bool MapAnalysis::PruneSmallRegions() {
    bool changed = false;
    for (uint i = 0; i < m_graph.size();) {
        if (m_graph[i].Order() == 1 && m_graph[i].Radius() < FixedPoint(1.5f)) {
            RemoveGraphCell(i);
            changed = true;
            --i;
        }
        ++i;
    }
    return changed;
}

// Linux XP2 RVA 0x2cf8080
void MapAnalysis::MarkRegions() {
    for (auto& cell : m_graph) {
        if (cell.Order() != 2) {
            cell.MakeRegionNode();
        } else {
            const auto radSq = cell.Radius() * cell.Radius() * FixedPoint(3);
            bool isRegion = radSq > FixedPoint(12.0f);
            if (isRegion) {
                for (const auto& check : m_graph) {
                    FloatCoord delta;
                    delta.x = cell.Center().x - check.Center().x;
                    delta.y = cell.Center().y - check.Center().y;
                    const auto distSq = (delta.x + delta.y / FixedPoint(2)) *
                                        (delta.x + delta.y / FixedPoint(2)) * FixedPoint(3) +
                                        delta.y * delta.y * FixedPoint(2.25f);
                    if (distSq > FixedPoint(0.0f) && distSq <= radSq) {
                        if (check.Radius() >= cell.Radius()) {
                            isRegion = false;
                            break;
                        }
                    }
                }
            }
            if (isRegion) cell.MakeRegionNode();
        }
    }
}

// Linux XP2 RVA 0x2cf83d0
void MapAnalysis::FindChokePoints() {
    const int size = m_graph.size();
    for (int i = 0; i < size; ++i) {
        if (!m_graph[i].IsRegion()) continue;
        const uint order = m_graph[i].Order();
        for (uint j = 0; j < order; ++j) {
            auto radius = m_graph[i].Radius();
            int minimum = i;
            int previous = i;
            int next = m_graph[i].GetLink(j);
            while (!m_graph[next].IsRegion()) {
                if (m_graph[next].Radius() <= radius) {
                    radius = m_graph[next].Radius();
                    minimum = next;
                }
                const bool forward = m_graph[next].GetLink(0) == previous;
                const int outgoing = m_graph[next].GetLink(forward);
                previous = next;
                next = outgoing;
            }
            if (m_graph[next].Radius() < radius) {
                radius = m_graph[next].Radius();
                minimum = next;
            }
            if (next <= i) continue;
            m_graph[minimum].MakeChokePoint(i, next);
            uint k = 0;
            while (k < m_graph[i].Order()) {
                if (m_graph[i].GetLink(k) == minimum) goto nextEndpoint;
                ++k;
            }
            if (minimum != i) {
                m_graph[minimum].LinkTo(i);
                m_graph[i].LinkTo(minimum);
            }
        nextEndpoint:
            k = 0;
            while (k < m_graph[next].Order()) {
                if (m_graph[next].GetLink(k) == minimum) goto nextPair;
                ++k;
            }
            if (minimum != next) {
                m_graph[next].LinkTo(minimum);
                m_graph[minimum].LinkTo(next);
            }
        nextPair:;
        }
    }
}

} // namespace GameCore::Map

namespace GameCore::Map {
MapAnalysis::~MapAnalysis() = default;
}
