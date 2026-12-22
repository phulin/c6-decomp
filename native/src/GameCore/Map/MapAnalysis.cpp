#include "FixedPointT.inl"
#include "GameCore/TPlotCoord2.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/CircumCircleFuncPtr.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "HEXVec.hpp"
#include "String/BasicA.hpp"
#include "String/BasicT.inl"
#include "String/Buffer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <tuple>

// Linux XP2 RVA 0x2cf55b0
void GameCore::Map::MapAnalysis::Initialize() {
    this->m_isInitialized = true;
}

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf54a0
MapAnalysis::MapAnalysis() : m_isInitialized(false) {}

} // namespace GameCore::Map

namespace GameCore::Map {
static CircumCircleFuncPtr CircumCircleFunc;

namespace {
using CircumInt = int;
constexpr CircumInt circumUnit = 256;

CircumInt circumFixed(float value) {
    return static_cast<CircumInt>(std::floor(value * circumUnit));
}

float circumReal(CircumInt value) {
    return static_cast<float>(value) / circumUnit;
}

CircumInt circumMul(CircumInt a, CircumInt b) {
    return static_cast<CircumInt>((static_cast<std::int64_t>(a) * b) >> 8);
}

CircumInt circumDivide(CircumInt a, CircumInt b) {
    return static_cast<CircumInt>(static_cast<std::int64_t>(a) * circumUnit / b);
}

CircumInt circumSquare(CircumInt value) {
    return circumMul(value, value);
}

CircumInt circumProjected(const GameCore::PlotCoord& point) {
    return point.x * 2 + point.y;
}

CircumInt circumDeterminant(const std::array<CircumInt, 3>& a,
                            const std::array<CircumInt, 3>& b) {
    return CircumInt(static_cast<std::uint32_t>(circumMul(a[0], b[1])) -
                     static_cast<std::uint32_t>(circumMul(a[0], b[2])) +
                     static_cast<std::uint32_t>(circumMul(a[1], b[2])) -
                     static_cast<std::uint32_t>(circumMul(a[1], b[0])) +
                     static_cast<std::uint32_t>(circumMul(a[2], b[0])) -
                     static_cast<std::uint32_t>(circumMul(a[2], b[1])));
}
} // namespace

static bool CircumCircleStd(const GameCore::PlotCoord& a,
                            const GameCore::PlotCoord& b,
                            const GameCore::PlotCoord& c,
                            GameCore::Map::FloatCoord& out,
                            GameCore::FixedPoint& radius) {
    std::array<CircumInt, 3> m{}, x{}, y{};
    const GameCore::PlotCoord points[3] = {a, b, c};
    for (int i = 0; i < 3; ++i) {
        m[i] = circumFixed(GameCore::Map::HexMagnitudeSq(points[i]));
        x[i] = circumProjected(points[i]) * 128;
        y[i] = points[i].y * 384;
    }
    CircumInt u = circumMul(circumDeterminant(m, y), 128);
    CircumInt w = circumMul(circumDeterminant(x, m), 128);
    const CircumInt d = circumDeterminant(x, y);
    if (!d) return false;
    u = circumDivide(u, d);
    w = circumDivide(w, d);
    float z = 0.0f;
    for (int i = 0; i < 3; ++i) {
        const int j = (i + 1) % 3;
        const int k = (i + 2) % 3;
        z += circumReal(x[i]) * circumReal(CircumInt(
            static_cast<std::uint32_t>(circumMul(y[j], m[k])) -
            static_cast<std::uint32_t>(circumMul(y[k], m[j]))));
    }
    const CircumInt r2 = CircumInt(
        static_cast<std::uint32_t>(circumDivide(circumFixed(z), d)) +
        static_cast<std::uint32_t>(circumSquare(u) / 3) +
        static_cast<std::uint32_t>(circumSquare(w)));
    CircumInt rawRadius;
    if (r2 >= 0) {
        rawRadius = circumFixed(std::sqrt(circumReal(r2)));
    } else {
        const GameCore::PlotCoord p{b - a};
        const GameCore::PlotCoord q{c - b};
        const GameCore::PlotCoord r{a - c};
        const auto length = [](const GameCore::PlotCoord& v) {
            return circumFixed(std::sqrt(GameCore::Map::HexMagnitudeSq(v)));
        };
        const CircumInt cross = circumFixed(
            (circumProjected(q) * r.y - circumProjected(r) * q.y) * 0.5f * 2.5980761f);
        const CircumInt sine = circumDivide(cross, circumMul(length(q), length(r)));
        if (!sine) return false;
        rawRadius = circumDivide(length(p), 2 * sine);
    }
    out.x.SetRaw((u - w) / 3);
    out.y.SetRaw(w * 2 / 3);
    radius.SetRaw(rawRadius);
    return true;
}

static bool CircumCircleRanged(const GameCore::PlotCoord& a,
                               const GameCore::PlotCoord& b,
                               const GameCore::PlotCoord& c,
                               GameCore::Map::FloatCoord& out,
                               GameCore::FixedPoint& radius) {
    const GameCore::PlotCoord offset(std::min(a.x, std::min(b.x, c.x)),
                                     std::min(a.y, std::min(b.y, c.y)));
    const GameCore::PlotCoord adjustedA{a - offset};
    const GameCore::PlotCoord adjustedB{b - offset};
    const GameCore::PlotCoord adjustedC{c - offset};
    if (!CircumCircleStd(adjustedA, adjustedB, adjustedC, out, radius)) return false;
    out.x += GameCore::FixedPoint(offset.x);
    out.y += GameCore::FixedPoint(offset.y);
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
    if (a == x || a == y) return false;
    const int projected = a.y + a.x * 2;
    const int projectedX = x.x * 2 + x.y;
    const int projectedY = y.x * 2 + y.y;
    const int maxProjected = std::max(projectedX, projectedY);
    if (projected > maxProjected) return false;
    const int minProjected = std::min(projectedX, projectedY);
    if (projected < minProjected) return false;
    const int maxY = std::max(x.y, y.y);
    if (a.y > maxY) return false;
    const int minY = std::min(x.y, y.y);
    return a.y >= minY;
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
    if (orient3 != orient4 && orient1 != orient2 &&
        orient1 * orient2 * orient3 * orient4) return true;
    if (!orient1 && onSegment(q1, p1, p2)) return true;
    if (!orient2 && onSegment(q2, p1, p2)) return true;
    if (!orient3 && onSegment(p1, q1, q2)) return true;
    return !orient4 && onSegment(p2, q1, q2);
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
    if (map->GetGridWidth() > 106 || map->GetGridHeight() >= 67)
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
    const auto& verts = m_verts;
    auto& regions = m_regions;
    scratchSpace.reserve(regions.size() / 2 + 1);
    for (uint i = 0; i < regions.size(); i += 2) {
        if (i < regions.size() - 1) {
            scratchSpace.push_back(GameCore::Map::MergeRegion(verts, regions[i], regions[i + 1]));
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
    if (log) log->Message("Merging cells");
    while (true) {
        if (log) {
            for (auto& cell : m_graph) cell.Log(log);
        }
        if (!MergeGraphRegions(log)) break;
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
                plot = map->GetPlotFromDeltaWithRangeCheck(center, -i, j, range);
                if (plot && (plot->IsImpassable() || plot->IsWater()))
                    cell.ChangeRadius(GameCore::Map::GetDistToCell(plot->GetLocation(), center, offset));
                plot = map->GetPlotFromDeltaWithRangeCheck(center, i, -j, range);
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
        auto& region = m_regions[0];
        GameCore::PlotCoord endA;
        GameCore::PlotCoord endB;
        GameCore::PlotCoord endC;
        const uint tri = region.FindTriangleContainingPoint(cell.Center(), endA, endB);
        if (!region.GetVerts(tri, endA, endB, endC)) continue;

        int smallestSideLength = -1;
        GameCore::PlotCoord endpointA;
        GameCore::PlotCoord endpointB;
        GameCore::Map::FloatCoord zero(0.0f, 0.0f);
        for (uint i = 0; i < cell.m_chokePointCells.size(); i += 2) {
            for (uint j = 0; j < 2; ++j) {
                const GameCore::Map::FloatCoord& connectionCenter =
                    m_graph[cell.m_chokePointCells[i + j]].Center();
                bool crossed = false;
                if (GameCore::Map::intersects(cell.Center(), connectionCenter, endA, endB)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endA, endB, zero).AsInt();
                    if (sideLength >= 2) {
                        if (smallestSideLength < 0 || sideLength < smallestSideLength) {
                            endpointA = endA;
                            endpointB = endB;
                            smallestSideLength = sideLength;
                        }
                        crossed = true;
                    }
                }
                if (!crossed && GameCore::Map::intersects(cell.Center(), connectionCenter, endB, endC)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endB, endC, zero).AsInt();
                    if (sideLength >= 2) {
                        if (smallestSideLength < 0 || sideLength < smallestSideLength) {
                            endpointA = endB;
                            endpointB = endC;
                            smallestSideLength = sideLength;
                        }
                        crossed = true;
                    }
                }
                if (!crossed && GameCore::Map::intersects(cell.Center(), connectionCenter, endC, endA)) {
                    const int sideLength = GameCore::Map::GetHexDistToCellSq(endC, endA, zero).AsInt();
                    if (sideLength >= 2) {
                        if (smallestSideLength < 0 || sideLength < smallestSideLength) {
                            endpointA = endC;
                            endpointB = endA;
                            smallestSideLength = sideLength;
                        }
                    }
                }
                if (smallestSideLength >= 0 &&
                    !(cell.IsRegion() && connectionCenter == cell.Center())) continue;

                GameCore::FixedPoint bestDist(-1);
                GameCore::FixedPoint sideDist = GameCore::Map::DistToLineSq(endA, endB, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    endpointA = endA;
                    endpointB = endB;
                    bestDist = sideDist;
                }
                sideDist = GameCore::Map::DistToLineSq(endB, endC, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    endpointA = endB;
                    endpointB = endC;
                    bestDist = sideDist;
                }
                sideDist = GameCore::Map::DistToLineSq(endC, endA, cell.Center());
                if (bestDist < GameCore::FixedPoint(0) || sideDist < bestDist) {
                    endpointA = endC;
                    endpointB = endA;
                    bestDist = sideDist;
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
    if (m_graph[chokePoint].m_chokePointCells.size()) return false;
    RemoveGraphCell(chokePoint);
    return true;
}

// Linux XP2 RVA 0x2cf87b0
bool MapAnalysis::MergeGraphRegions(GameCore::Interfaces::ILogFile1* log) {
    int biggestUnprunedChokePoint = -1;
    GameCore::FixedPoint chokePointRadius(0);
    for (int i = 0; i < static_cast<int>(m_graph.size()); ++i) {
        GameCore::Map::RegionCell& cell = m_graph[i];
        if (!cell.IsChokePoint() || cell.HasBeenPruned()) continue;
        if (biggestUnprunedChokePoint < 0 || cell.Radius() > chokePointRadius) {
            biggestUnprunedChokePoint = i;
            chokePointRadius = cell.Radius();
        }
    }
    if (biggestUnprunedChokePoint < 0) return false;

    m_graph[biggestUnprunedChokePoint].MarkPruned();
    if (log && log->IsEnabled()) log->Message("Choke point %d", biggestUnprunedChokePoint);
    for (uint i = 0; i < m_graph[biggestUnprunedChokePoint].m_chokePointCells.size();) {
        const int regionA = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i];
        const int regionB = m_graph[biggestUnprunedChokePoint].m_chokePointCells[i + 1];
        const GameCore::FixedPoint regionARadius = m_graph[regionA].Radius();
        const GameCore::FixedPoint regionBRadius = m_graph[regionB].Radius();
        bool skip = (m_graph[regionA].IsChokePoint() && regionARadius > chokePointRadius) ||
                    (m_graph[regionB].IsChokePoint() && regionBRadius > chokePointRadius);
        if (regionA == biggestUnprunedChokePoint) {
            skip |= chokePointRadius < regionBRadius *
                GameCore::FixedPoint(regionBRadius < regionARadius ? 0.9f : 0.85f);
        } else if (regionB == biggestUnprunedChokePoint) {
            skip |= chokePointRadius < regionARadius *
                GameCore::FixedPoint(regionARadius < regionBRadius ? 0.9f : 0.85f);
        } else {
            const GameCore::FixedPoint smaller = regionARadius < regionBRadius ? regionARadius : regionBRadius;
            const GameCore::FixedPoint larger = regionARadius < regionBRadius ? regionBRadius : regionARadius;
            skip |= chokePointRadius < smaller * GameCore::FixedPoint(0.9f) &&
                    chokePointRadius < larger * GameCore::FixedPoint(0.85f);
        }
        if (skip) {
            i += 2;
            continue;
        }
        const int removeRegion = regionARadius < regionBRadius ? regionA : regionB;
        const int mergeRegion = regionARadius < regionBRadius ? regionB : regionA;
        if (log && log->IsEnabled()) log->Message("Merging %d into %d", removeRegion, mergeRegion);
        if (MergeCells(removeRegion, mergeRegion, biggestUnprunedChokePoint)) break;
        if (removeRegion < biggestUnprunedChokePoint) --biggestUnprunedChokePoint;
        i += 2;
    }
    return true;
}

// Linux XP2 RVA 0x2cf8d40
void MapAnalysis::MarkMapCells(const GameCore::PlotCoord& a,
                               const GameCore::PlotCoord& b,
                               GameCore::Interfaces::ILogFile1* log,
                               const GameCore::Map::FloatCoord& center,
                               uint tri) {
    String::BasicA logMessage;
    String::BasicA temp;
    String::Buffer<128, String::ASCII> buffer;
    logMessage.Empty();

    GameCore::PlotCoord start = a;
    GameCore::PlotCoord end = b;
    if (std::tie(start.x, start.y) > std::tie(end.x, end.y)) std::swap(start, end);
    const GameCore::PlotCoord delta = end - start;
    const int steps = GameCore::Map::Hexspace::Distance(delta.x, delta.y);
    HEXVec curPos(static_cast<float>(start.x), static_cast<float>(start.y), static_cast<float>(-start.x - start.y));
    HEXVec hexDelta(static_cast<float>(delta.x), static_cast<float>(delta.y));
    if (steps) {
        hexDelta.x /= steps;
        hexDelta.y /= steps;
        hexDelta.z = -hexDelta.x - hexDelta.y;
    }

    const GameCore::Map::Instance* map = GameCore::Context::Globals::GetMap();
    start.x = GameCore::Map::Hexspace::XToPlotX(start);
    end.x = GameCore::Map::Hexspace::XToPlotX(end);
    GameCore::IDType chokedArea = GameCore::IDType(-1);
    GameCore::IDType chokedLandmass = GameCore::IDType(-1);
    bool goodChokePointLine = true;
    for (int i = 0; i < steps; ++i) {
        GameCore::PlotCoord cur = GameCore::Map::HexVecIterate(curPos, hexDelta);
        cur.x = GameCore::Map::Hexspace::XToPlotX(cur.x, cur.y);
        buffer.Format("%d:%d,", cur.x, cur.y);
        logMessage.Append(buffer);
        if (cur != start && cur != end) {
            const GameCore::Map::Plot::Instance* plot = map->GetPlot(cur);
            const GameCore::IDType area = plot->GetArea()->GetID();
            if (chokedArea == GameCore::IDType(-1)) {
                chokedLandmass = plot->GetLandmass()->GetID();
                chokedArea = area;
            } else if (chokedArea != area) {
                goodChokePointLine = false;
            }
        }
        bool found = false;
        for (const auto& point : m_chokePoints) {
            if (point == cur) {
                found = true;
                break;
            }
        }
        if (!found) m_chokePoints.push_back(cur);
    }

    if (goodChokePointLine) {
        GameCore::PlotCoord endpointA(GameCore::Map::Hexspace::XToPlotX(a), a.y);
        GameCore::PlotCoord endpointB(GameCore::Map::Hexspace::XToPlotX(b), b.y);
        const GameCore::Map::Plot::Instance* pEndA = map->GetPlot(endpointA);
        const GameCore::Map::Plot::Instance* pEndB = map->GetPlot(endpointB);
        ChokePointLine chokeLine(*pEndA, *pEndB, chokedArea, chokedLandmass);
        bool found = false;
        for (const auto& line : m_storedChokePoints) {
            if (line == chokeLine) {
                found = true;
                break;
            }
        }
        if (!found) m_storedChokePoints.push_back(chokeLine);
    }

    if (log && log->IsEnabled()) {
        temp.Format(", %3.2f:%3.2f, Tri: %d, %d:%d, %d:%d",
                    center.x.AsFloat(), center.y.AsFloat(), tri,
                    GameCore::Map::Hexspace::XToPlotX(a), a.y,
                    GameCore::Map::Hexspace::XToPlotX(b), b.y);
        log->Message("%s, %s", logMessage.c_str(), temp.c_str());
    }
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d07170
const eastl::vector<GameCore::PlotCoord, eastl::allocator> & MapAnalysis::GetChokePoints() {
    return m_chokePoints;
}

// Linux XP2 RVA 0x2d063a0
const eastl::vector<GameCore::Map::MapAnalysis::ChokePointLine, eastl::allocator> & MapAnalysis::GetChokePointLines() {
    return m_storedChokePoints;
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2cf5560
MapAnalysis::~MapAnalysis() = default;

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

// Linux XP2 RVA 0x2cf7000
void MapAnalysis::PruneInterior() {
    m_regions[0].PruneUnitFaces();
    LogRegions();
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
    auto cell = m_graph.begin();
    const auto cellEnd = m_graph.end();
    for (; cell != cellEnd; ++cell) {
        if (cell->Order() != 2) {
            cell->MakeRegionNode();
            continue;
        }
        const auto limit = cell->Radius() * cell->Radius() * FixedPoint(3);
        if (!(limit > FixedPoint(12.0f))) continue;
        bool covered = false;
        auto other = m_graph.begin();
        const auto otherEnd = m_graph.end();
        for (; other != otherEnd; ++other) {
            FloatCoord delta;
            delta.x = cell->Center().x - other->Center().x;
            delta.y = cell->Center().y - other->Center().y;
            const auto distance = (delta.x + delta.y / FixedPoint(2)) *
                                  (delta.x + delta.y / FixedPoint(2)) * FixedPoint(3) +
                                  delta.y * delta.y * FixedPoint(2.25f);
            if (distance > FixedPoint(0.0f) && distance <= limit && other->Radius() >= cell->Radius()) {
                covered = true;
                break;
            }
        }
        if (!covered) cell->MakeRegionNode();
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
