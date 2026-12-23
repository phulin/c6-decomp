#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/Map/Area/Container.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/Hexspace/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/MapAnalysis.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Region/AreaContinentPair.hpp"
#include "GameCore/Map/Region/Chokepoint.inl"
#include "GameCore/Map/Region/Container.hpp"
#include "GameCore/Map/Region/ContinentMarking.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Map/Region/RegionSplitter.inl"
#include "GameCore/Pathfinder/InitializationParameters.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Pathfinder/WorkingNode.hpp"
#include "GameCore/PlotCoord.inl"
#include "GameCore/TPlotCoord2.inl"
#include "RecycledIDContainer.inl"
#include "TFGXInt2.inl"
#include "Types/Vector.inl"
#include "fastdelegate/FastDelegate5.inl"
#include "fastdelegate/MakeDelegate.inl"

#include <algorithm>
#include <EASTL/sort.h>
#include <utility>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d04580
void Builder::Initialize() {
    m_isInitialized = true;
    m_regionAnalyzer.Initialize();

    if (m_regionFinder != nullptr) {
        if (m_regionFinder->GetWidth() != m_map->GetGridWidth() ||
            m_regionFinder->GetHeight() != m_map->GetGridHeight()) {
            delete m_regionFinder;
            m_regionFinder = nullptr;
        } else {
            m_regionFinder->SetWrap(m_map->IsWrapX(), m_map->IsWrapY());
            m_regionFinder->ForceReset();
        }
    }

    if (m_regionFinder != nullptr) return;
    m_regionFinder = new GameCore::Pathfinder::Instance();

    GameCore::Pathfinder::InitializationParameters params;
    params.iColumns = m_map->GetGridWidth();
    params.iRows = m_map->GetGridHeight();
    params.bWrapX = m_map->IsWrapX();
    params.bWrapY = m_map->IsWrapY();
    params.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Builder::PathDest);
    params.ValidDelegate = fastdelegate::MakeDelegate(this, &Builder::RegionValid);
    params.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Builder::JoinRegion);
    m_regionFinder->Initialize(params);
}

// Linux XP2 RVA 0x2d04730
int Builder::PathDest(int toX, int toY, const void *, GameCore::Pathfinder::Instance * finder) {
    if (finder->GetDestX() == toX && finder->GetDestY() == toY) return 1;
    return 0;
}

// Linux XP2 RVA 0x2d04770
int Builder::RegionValid(GameCore::Pathfinder::WorkingNode * parent,
                         GameCore::Pathfinder::WorkingNode * node, int,
                         const void *, GameCore::Pathfinder::Instance *) {
    if (m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsImpassable()) return false;
    if (m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsWater()) return false;
    if (!parent) return true;

    const GameCore::PlotCoord nodePoint(node->m_iX, node->m_iY);
    auto childChokePoint = m_regionAnalyzer.GetChokePoints().begin();
    const auto childSearchEnd = m_regionAnalyzer.GetChokePoints().end();
    while (childChokePoint != childSearchEnd && !(*childChokePoint == nodePoint))
        ++childChokePoint;
    const auto childChokeEnd = m_regionAnalyzer.GetChokePoints().end();
    if (m_map->GetPlotUnchecked(nodePoint)->GetRegion() == m_buildRegion) return false;

    const GameCore::PlotCoord parentPoint(parent->m_iX, parent->m_iY);
    auto parentChokePoint = m_regionAnalyzer.GetChokePoints().begin();
    const auto parentChokeEnd = m_regionAnalyzer.GetChokePoints().end();
    while (parentChokePoint != parentChokeEnd && !(*parentChokePoint == parentPoint))
        ++parentChokePoint;
    if (childChokePoint == childChokeEnd &&
        parentChokePoint == m_regionAnalyzer.GetChokePoints().end())
        return true;

    const GameCore::PlotCoord normalizedNode(
        GameCore::Map::Hexspace::PlotXToX(nodePoint), nodePoint.y);
    const GameCore::PlotCoord normalizedParent(
        GameCore::Map::Hexspace::PlotXToX(parentPoint), parentPoint.y);

    for (auto & chokepoint : m_map->EditRegions().EditChokepoints()) {
        const bool nodeInside = childChokePoint != childChokeEnd && chokepoint.Contains(nodePoint);
        const bool parentInside = parentChokePoint != parentChokeEnd && chokepoint.Contains(parentPoint);
        if (!nodeInside && !parentInside) continue;

        if (nodeInside && parentInside) {
            const GameCore::PlotCoord normalizedStart(
                GameCore::Map::Hexspace::PlotXToX(chokepoint.GetStart()), chokepoint.GetStart().y);
            const GameCore::PlotCoord normalizedEnd(
                GameCore::Map::Hexspace::PlotXToX(chokepoint.GetEnd()), chokepoint.GetEnd().y);
            if (!GameCore::Map::MapAnalysis::intersects(
                    normalizedStart, normalizedEnd, normalizedNode, normalizedParent))
                return true;
            if (!GameCore::Map::MapAnalysis::orientation(normalizedNode, normalizedStart, normalizedEnd))
                return true;
            if (!GameCore::Map::MapAnalysis::orientation(normalizedParent, normalizedStart, normalizedEnd))
                return true;
            if (chokepoint.JoinRegion(m_buildRegion->GetID()))
                m_buildRegion->JoinTo(chokepoint.GetID());
            return false;
        }

        const GameCore::PlotCoord normalizedStart(
            GameCore::Map::Hexspace::PlotXToX(chokepoint.GetStart()), chokepoint.GetStart().y);
        const GameCore::PlotCoord normalizedEnd(
            GameCore::Map::Hexspace::PlotXToX(chokepoint.GetEnd()), chokepoint.GetEnd().y);
        auto * regionParent = m_map->GetPlotUnchecked(parentPoint)->GetRegion();
        (void)regionParent;
        if (!GameCore::Map::MapAnalysis::intersects(
                normalizedStart, normalizedEnd, normalizedNode, normalizedParent))
            continue;
        if (!GameCore::Map::MapAnalysis::orientation(normalizedParent, normalizedStart, normalizedEnd))
            return false;
        if (!GameCore::Map::MapAnalysis::orientation(normalizedNode, normalizedStart, normalizedEnd))
            return false;
        if (chokepoint.JoinRegion(m_buildRegion->GetID()))
            m_buildRegion->JoinTo(chokepoint.GetID());
        return !m_map->GetPlotUnchecked(nodePoint)->GetRegion();
    }
    return true;
}

// Linux XP2 RVA 0x2d04c60
int Builder::JoinRegion(GameCore::Pathfinder::WorkingNode *,
                        GameCore::Pathfinder::WorkingNode * node, int data,
                        const void *, GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        m_map->EditPlotUnchecked(node->m_iX, node->m_iY)->m_pkRegion = m_buildRegion;
        m_buildRegion->ChangePlotCount(1);
        m_buildRegion->SetArea(
            m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->GetArea()->GetID());
    }
    return true;
}

// Linux XP2 RVA 0x2d04ce0
void Builder::Uninitialize() {
    delete m_regionFinder;
    m_regionFinder = nullptr;
    m_buildRegion = nullptr;
    m_regionAnalyzer.Uninitialize();
    m_isInitialized = false;
}

// Linux XP2 RVA 0x2d04d20
void Builder::Recalculate() {
    const int numPlots = m_map->GetPlotCount();
    for (int i = 0; i < numPlots; ++i)
        m_map->EditPlotUnchecked(i)->m_pkRegion = nullptr;
    m_map->EditRegions().Clear();
    Calculate();
}

// Linux XP2 RVA 0x2d04d80
void Builder::Calculate() {
    m_regionAnalyzer.AnalyzeWholeMap();
    const int plotCount = m_map->GetPlotCount();
    for (const auto & line : m_regionAnalyzer.GetChokePointLines()) {
        auto * chokepoint = m_map->EditRegions().AddChokepoint();
        chokepoint->Initialize(chokepoint->GetID(), line.EndPointA, line.EndPointB);
    }

    const bool wasWrapX = m_regionFinder->IsWrapX();
    const bool wasWrapY = m_regionFinder->IsWrapY();
    m_regionFinder->SetWrap(false, false);
    m_regionFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Builder::RegionValid));
    m_regionFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Builder::JoinRegion));

    for (int i = 0; i < plotCount; ++i) {
        auto * plot = m_map->EditPlotUnchecked(i);
        if (!plot || plot->GetRegion() || plot->IsImpassable() || plot->IsWater()) continue;

        auto * region = m_map->EditRegions().Add();
        region->Initialize(region->GetID());
        plot->m_pkRegion = region;
        m_buildRegion = region;
        m_regionFinder->GeneratePath(plot->GetX(), plot->GetY(), -1, -1, 0, false);
    }

    auto & allRegions = m_map->EditRegions();
    for (const auto & chokepoint : m_map->EditRegions().GetChokepoints()) {
        if (chokepoint.NumRegions() == 1) {
            for (auto & region : allRegions)
                region.BreakLinkTo(chokepoint.GetID());
        } else {
            (void)chokepoint.NumRegions();
        }
    }
    m_regionFinder->SetWrap(wasWrapX, wasWrapY);
}

// Linux XP2 RVA 0x2d050b0
int Builder::BuildContinents(int nDesiredContinents, int nMinContinentSize,
                             const ContinentTypesArray aContinentIDs) {
    struct AreaSplits {
        GameCore::IDType area;
        int splits;
        int plots;

        AreaSplits(GameCore::IDType areaID, int plotCount, int)
            : area(areaID), splits(1), plots(plotCount) {}

        bool operator<(const AreaSplits & rhs) const {
            return float(plots) / splits > float(rhs.plots) / rhs.splits;
        }
    };

    ::Types::Vector<AreaSplits, ::Types::LinearAlloc::Default<1, 0>> areaSplits;
    int nContinents = 0;
    int nMaxPlots = 0;
    GameCore::IDType iLargestAreaID = 0;

    for (const auto & area : m_map->GetAreas().GetAreas()) {
        if (area.IsWater()) continue;
        if (area.GetPlotCount() > nMaxPlots) {
            iLargestAreaID = area.GetID();
            nMaxPlots = area.GetPlotCount();
        }
        if (area.GetPlotCount() > nMinContinentSize) {
            AreaSplits splits(area.GetID(), area.GetPlotCount(), nMinContinentSize);
            areaSplits.push_back(std::move(splits));
            ++nContinents;
        }
    }

    eastl::sort(areaSplits.begin(), areaSplits.end());
    if (areaSplits.size() == 0) {
        if (iLargestAreaID == 0) return 0;
        AreaSplits splits(iLargestAreaID, nMaxPlots, nMinContinentSize);
        areaSplits.push_back(std::move(splits));
    }

    while (nContinents < nDesiredContinents) {
        ++areaSplits[0].splits;
        ++nContinents;
        for (std::size_t i = 1; i < areaSplits.size(); ++i) {
            if (areaSplits[i - 1] < areaSplits[i]) break;
            std::swap(areaSplits[i - 1], areaSplits[i]);
        }
    }
    while (nContinents > nDesiredContinents) {
        --nContinents;
        areaSplits.pop_back();
    }
    if (areaSplits.size() == 0) return 0;

    RegionSplitter splitter(m_map);
    ContinentList continents;
    for (const auto & splits : areaSplits)
        splitter.SplitAreaIntoContinents(continents, splits.area, splits.splits,
                                         nMinContinentSize, aContinentIDs);

    ::Types::Vector<AreaContinentPair, ::Types::LinearAlloc::Default<1, 0>> remaining;
    for (const auto & area : m_map->GetAreas().GetAreas()) {
        if (area.IsWater() || area.IsMountains() || area.IsCanyons() ||
            !area.GetPlotCount()) continue;
        bool found = false;
        for (const auto & splits : areaSplits) {
            if (splits.area == area.GetID()) {
                found = true;
                break;
            }
        }
        if (found) continue;
        auto & pair = remaining.emplace_back();
        pair.iArea = area.GetID();
        pair.eContinent = static_cast<GameCore::ContinentTypes>(-1);
        pair.hiCentroid.i = 0;
        pair.hiCentroid.j = 0;
        pair.hiCentroid.k = 0;
        pair.nPlots = 0;
    }

    if (remaining.size() != 0) {
        const int remainingPlotCount = m_map->GetPlotCount();
        for (int i = 0; i < remainingPlotCount; ++i) {
            const auto * plot = m_map->GetPlotUnchecked(i);
            if (!plot->GetArea()) continue;
            const GameCore::IDType areaID = plot->GetArea()->GetID();
            if (remaining.size()) {
                for (uint ii = 0; ii < remaining.size(); ++ii) {
                    auto & pair = remaining[ii];
                    if (pair.iArea != areaID) continue;
                    const FGXInt2 position(plot->GetX(), plot->GetY());
                    pair.hiCentroid += splitter.ToHexFromGrid(position);
                    ++pair.nPlots;
                    break;
                }
            }
        }
        if (remaining.size()) {
            for (uint ii = 0; ii < remaining.size(); ++ii) {
                auto & pair = remaining[ii];
                const int divisor = m_map->GetAreas().Get(pair.iArea)->GetPlotCount();
                HEXVec_i centroid(pair.hiCentroid);
                centroid.i /= divisor;
                centroid.j /= divisor;
                centroid.k = -(centroid.i + centroid.j);
                pair.hiCentroid = centroid;
            }
        }
        splitter.AssignAreasToContinents(remaining.to_array(), continents);

        const int plotCount = m_map->GetPlotCount();
        for (int i = 0; i < plotCount; ++i) {
            auto * plot = m_map->EditPlotUnchecked(i);
            if (plot->IsWater() || plot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
            for (const auto & pair : remaining) {
                if (pair.iArea != plot->GetArea()->GetID()) continue;
                m_map->GetTerrainBuilder().SetContinentType(plot, pair.eContinent);
                break;
            }
        }
    }

    if (aContinentIDs.size()) splitter.FillRemainingLandTiles(aContinentIDs);
    return nDesiredContinents;
}

// Linux XP2 RVA 0x2d04570
Builder::~Builder() = default;

} // namespace GameCore::Map::Region

namespace GameCore::Map {

// Linux XP2 RVA 0x2d04550
Region::Builder::Builder(GameCore::Map::Instance * map) : m_isInitialized(false), m_map(map), m_regionFinder(nullptr) {}

} // namespace GameCore::Map
