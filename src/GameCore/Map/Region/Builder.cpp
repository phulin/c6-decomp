#include "GameCore/Map/Region/Builder.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "HEXVec_i.inl"
#include "GameCore/Map/Area/Container.inl"
#include "GameCore/Map/Area/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Plot/GeographyAccess.inl"
#include "GameCore/Map/Plot/ContinentAccess.inl"
#include "GameCore/Map/Plot/Instance.inl"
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
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/TPlotCoord2.inl"
#include "RecycledIDContainer.inl"
#include "TFGXInt2.inl"
#include "Types/Vector.inl"
#include "fastdelegate/FastDelegate5.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "au/GameCore/Map/Region/Builder.cpp.h"

#include <algorithm>
#include <EASTL/sort.h>
#include <utility>

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d04550
Builder::Builder(GameCore::Map::Instance* map)
    : m_isInitialized(false), m_map(map), m_regionFinder(nullptr) {}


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
    if (m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsImpassable() ||
        m_map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsWater()) return false;
    if (!parent) return true;

    const GameCore::PlotCoord nodePoint(node->m_iX, node->m_iY);
    const bool nodeIsChoke =
        std::find(m_regionAnalyzer.GetChokePoints().begin(),
                  m_regionAnalyzer.GetChokePoints().end(), nodePoint) !=
        m_regionAnalyzer.GetChokePoints().end();
    const GameCore::Map::Region::Instance *const regionNode =
        m_map->GetPlotUnchecked(nodePoint)->GetRegion();
    if (regionNode == m_buildRegion) return false;

    const GameCore::PlotCoord parentNode(parent->m_iX, parent->m_iY);
    const bool parentIsChoke =
        std::find(m_regionAnalyzer.GetChokePoints().begin(),
                  m_regionAnalyzer.GetChokePoints().end(), parentNode) !=
        m_regionAnalyzer.GetChokePoints().end();
    if (nodeIsChoke || parentIsChoke) {
        const GameCore::PlotCoord normalizedNode(
            GameCore::Map::Hexspace::PlotXToX(nodePoint), nodePoint.y);
        const GameCore::PlotCoord normalizedParent(
            GameCore::Map::Hexspace::PlotXToX(parentNode), parentNode.y);

        for (auto & chokeRegion : m_map->EditRegions().EditChokepoints()) {
            const bool chokeContainsNode = nodeIsChoke && chokeRegion.Contains(nodePoint);
            const bool chokeContainsParent = parentIsChoke && chokeRegion.Contains(parentNode);

            if (chokeContainsNode && chokeContainsParent) {
                const GameCore::PlotCoord normalEndA(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetStart()), chokeRegion.GetStart().y);
                const GameCore::PlotCoord normalEndB(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetEnd()), chokeRegion.GetEnd().y);
                if (GameCore::Map::MapAnalysis::intersects(
                        normalEndA, normalEndB, normalizedNode, normalizedParent)) {
                    if (GameCore::Map::MapAnalysis::orientation(normalizedNode, normalEndA, normalEndB) ||
                        GameCore::Map::MapAnalysis::orientation(normalizedParent, normalEndA, normalEndB))
                        return false;
                }
                return true;
            } else if (chokeContainsNode || chokeContainsParent) {
                const GameCore::PlotCoord normalEndA(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetStart()), chokeRegion.GetStart().y);
                const GameCore::PlotCoord normalEndB(
                    GameCore::Map::Hexspace::PlotXToX(chokeRegion.GetEnd()), chokeRegion.GetEnd().y);
                const GameCore::Map::Region::Instance *const regionParent =
                    m_map->GetPlotUnchecked(parentNode)->GetRegion();
                (void)regionParent;
                if (!GameCore::Map::MapAnalysis::intersects(
                        normalEndA, normalEndB, normalizedNode, normalizedParent))
                    continue;
                if (!GameCore::Map::MapAnalysis::orientation(normalizedParent, normalEndA, normalEndB))
                    return false;
                if (GameCore::Map::MapAnalysis::orientation(normalizedNode, normalEndA, normalEndB)) {
                    if (chokeRegion.JoinRegion(m_buildRegion->GetID()))
                        m_buildRegion->JoinTo(chokeRegion.GetID());
                    return false;
                }
                const GameCore::Map::Region::Instance *const currentNodeRegion =
                    m_map->GetPlotUnchecked(nodePoint)->GetRegion();
                if (currentNodeRegion == m_buildRegion) continue;
                if (chokeRegion.JoinRegion(m_buildRegion->GetID()))
                    m_buildRegion->JoinTo(chokeRegion.GetID());
                return !m_map->GetPlotUnchecked(nodePoint)->GetRegion();
            }
        }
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
    int iLargestAreaID = 0;
    int nMaxPlots = 0;
    int nContinents = 0;

    for (const auto & area : m_map->GetAreas().GetAreas()) {
        if (area.IsWater()) continue;
        if (area.GetPlotCount() > nMaxPlots) {
            iLargestAreaID = area.GetID();
            nMaxPlots = area.GetPlotCount();
        }
        if (area.GetPlotCount() > nMinContinentSize) {
            areaSplits.push_back(AreaSplits(area.GetID(), area.GetPlotCount(), nMinContinentSize));
            ++nContinents;
        }
    }

    eastl::sort(areaSplits.begin(), areaSplits.end());
    if (areaSplits.size() == 0) {
        if (iLargestAreaID == 0) return 0;
        areaSplits.push_back(AreaSplits(iLargestAreaID, nMaxPlots, nMinContinentSize));
    }

    while (nContinents < nDesiredContinents) {
        ++areaSplits[0].splits;
        ++nContinents;
        for (uint iPos = 1; iPos < areaSplits.size(); ++iPos) {
            if (areaSplits[iPos - 1] < areaSplits[iPos]) break;
            std::swap(areaSplits[iPos - 1], areaSplits[iPos]);
        }
    }
    while (nContinents > nDesiredContinents) {
        --nContinents;
        areaSplits.pop_back();
    }
    if (areaSplits.size() == 0) return 0;

    RegionSplitter splitter(m_map);
    ContinentList continents;
    for (const auto & splits : areaSplits) {
        const uint nStart = continents.size();
        (void)nStart;
        splitter.SplitAreaIntoContinents(continents, splits.area, splits.splits,
                                         nMinContinentSize, aContinentIDs);
    }

    {
        ::Types::Vector<AreaContinentPair, ::Types::LinearAlloc::Default<1, 0>> remaining;
        for (const auto & area : m_map->GetAreas().GetAreas()) {
            if (area.IsWater() || area.IsMountains() || area.IsCanyons() ||
                !area.GetPlotCount()) continue;
            bool found = false;
            for (const auto & splits : areaSplits) {
                if (area.GetID() == splits.area) {
                    found = true;
                    break;
                }
            }
            if (found) continue;
            auto & pair = remaining.emplace_back();
            pair.eContinent = static_cast<GameCore::ContinentTypes>(-1);
            pair.iArea = area.GetID();
            pair.hiCentroid.set(0, 0);
            pair.nPlots = 0;
        }

        if (remaining.size() != 0) {
            for (int i = 0; i < m_map->GetPlotCount(); ++i) {
                const auto * plot = m_map->GetPlotUnchecked(i);
                if (!plot->GetArea()) continue;
                const GameCore::IDType areaID = plot->GetArea()->GetID();
                for (uint ii = 0; ii < remaining.size(); ++ii) {
                    if (remaining[ii].iArea != areaID) continue;
                    const HEXVec_i hiPos = splitter.ToHexFromGrid(FGXInt2(plot->GetX(), plot->GetY()));
                    remaining[ii].hiCentroid += hiPos;
                    ++remaining[ii].nPlots;
                    break;
                }
            }
            for (uint ii = 0; ii < remaining.size(); ++ii) {
                const GameCore::Map::Area::Instance *pArea =
                    m_map->GetAreas().Get(remaining[ii].iArea);
                const int nPlots = pArea->GetPlotCount();
                HEXVec_i hiIn(remaining[ii].hiCentroid);
                remaining[ii].hiCentroid.set(hiIn.i / nPlots, hiIn.j / nPlots);
            }
            splitter.AssignAreasToContinents(remaining.to_array(), continents);

            for (int i = 0; i < m_map->GetPlotCount(); ++i) {
                auto * plot = m_map->EditPlotUnchecked(i);
                if (plot->IsWater() || plot->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
                const GameCore::IDType areaID = plot->GetArea()->GetID();
                for (const auto & pair : remaining) {
                    if (pair.iArea != areaID) continue;
                    m_map->GetTerrainBuilder().SetContinentType(plot, pair.eContinent);
                    break;
                }
            }
        }
    }

    if (aContinentIDs.size()) splitter.FillRemainingLandTiles(aContinentIDs);
    return nDesiredContinents;
}

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {
Builder::~Builder() = default;
}
