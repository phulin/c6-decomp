#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/AreaContinentPair.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridIndex.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/DynamicArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/MapAnalysis.auto.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Chokepoint.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/GridPolicy_Base.auto.inl"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/SquareGridPolicyX_OptionalWrapX.auto.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/Allocator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"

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
#ifdef _MSC_VER
    return toX == finder->GetDestX() && toY == finder->GetDestY();
#else
    if (finder->GetDestX() == toX && finder->GetDestY() == toY) return 1;
    return 0;
#endif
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

Builder::~Builder() = default;
}

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/RegionSplitter.hpp"
#include "Reconstruction/inc/Math/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_HexGrid.parts/DynamicHexGrid.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "Reconstruction/auto/Math/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"

namespace Platform {
void *memcpy(void *pDestination, const void *pSource, size_t nSize);
}

// Linux XP2 RVA 0x2d075e0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData() : mMark(254) {}

// Linux XP2 RVA 0x2d090a0
GameCore::Map::Region::RegionSplitter::MarkData::MarkData(uint8 mark) : mMark(mark) {}

namespace GameCore::Map::Region {

// Linux XP2 RVA 0x2d06de0
void RegionSplitter::FillRemainingLandTiles(
    const ::Types::ArrayWrapper<GameCore::ContinentTypes> aContinentIndices) {
    const FGXInt2 i2Dims = m_kTerrainGrid.GetDims();
    m_kTerrainGrid.SetAll(MarkData(254));
    MarkContinentListTiles(m_kTerrainGrid, aContinentIndices);
    uint nSeedPos = 0;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            if (m_kTerrainGrid.GetValue(i2Curr).mMark == 254) continue;
            const HEXVec_i hiCurr = m_kTerrainGrid.ToHexFromGrid(i2Curr);
            bool bFound = false;
            for (uint i = 0; i < 6; ++i) {
                const HEXVec_i &translation = HEXVec_i::TRANSLATIONS[i];
                const HEXVec_i hiNeighbor(hiCurr.i + translation.i,
                                          hiCurr.j + translation.j,
                                          hiCurr.k + translation.k);
                const FGXInt2 i2Neighbor = m_kTerrainGrid.ToIndexFromHex(hiNeighbor);
                if (!m_kTerrainGrid.IsIndexValid(i2Neighbor)) continue;
                if (m_kTerrainGrid.GetValueFromIndex(i2Neighbor.i, i2Neighbor.j).mMark == 254) {
                    bFound = true;
                    break;
                }
            }
            if (bFound) {
                SetFloodfillSeedLocation(nSeedPos++, hiCurr, m_kTerrainGrid,
                                         m_kTerrainGrid.GetValue(i2Curr).mMark);
            }
        }
    }
    ExecuteFloodfill(m_kTerrainGrid, nSeedPos, 254);

    FGXInt2 i2Plot;
    i2Plot.j = 0;
    for (; i2Plot.j < i2Dims.j; ++i2Plot.j) {
        i2Plot.i = 0;
        for (; i2Plot.i < i2Dims.i; ++i2Plot.i) {
            const GameCore::Map::Plot::Instance *plot = m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j);
            if ((plot->IsWater() && !plot->IsLake()) ||
                m_pMap->GetPlotUnchecked(i2Plot.i, i2Plot.j)->GetContinentType() != static_cast<GameCore::ContinentTypes>(-1)) continue;
            const GameCore::ContinentTypes eNewContinent =
                aContinentIndices[m_kTerrainGrid.GetValue(i2Plot).mMark];
            m_pMap->GetTerrainBuilder().SetContinentType(
                m_pMap->EditPlotUnchecked(i2Plot.i, i2Plot.j), eNewContinent);
        }
    }
}

// Linux XP2 RVA 0x2d07ce0
void RegionSplitter::CopyMarkGrid(MarkGrid &kDst, MarkGrid &kSrc) {
    MarkData *pDst = kDst.m_pData;
    MarkData *pSrc = kSrc.m_pData;
    Platform::memcpy(pDst, pSrc,
                     static_cast<size_t>(kDst.GetDims().i) * kDst.GetDims().j);
}

// Linux XP2 RVA 0x2d077a0
uint RegionSplitter::MarkPassableAreaTiles_Padded(
    GameCore::IDType nAreaID, MarkGrid &kGrid, uint8 mOutMark) {
    const FGXInt2 i2Dims = kGrid.GetDims();
    uint nMarked = 0;
    MarkData kPlotData;
    kPlotData.mMark = mOutMark;
    FGXInt2 i2Curr;
    i2Curr.j = 0;
    for (; i2Curr.j < i2Dims.j; ++i2Curr.j) {
        i2Curr.i = 0;
        for (; i2Curr.i < i2Dims.i; ++i2Curr.i) {
            const HEXVec_i hiPos = kGrid.ToHexFromGrid(i2Curr);
            const GameCore::Map::Plot::Instance *pPlot;
            {
                const auto *pMap = m_pMap;
                const GameCore::PlotCoord kLocation(
                    GameCore::Map::Hexspace::XToPlotX(hiPos.i, hiPos.j), hiPos.j);
                pPlot = pMap->GetPlot(kLocation);
            }
            if (pPlot->GetArea()->GetID() == nAreaID) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
                continue;
            }
            if (pPlot->IsWater()) continue;
            int mImpassibleNeighbors = 0;
            for (int i = 0; i < 6; ++i) {
                const HEXVec_i hiNeighbor = hiPos + HEXVec_i::TRANSLATIONS_CLOCKWISE[i];
                const FGXInt2 i2NeighborIndex = kGrid.ToIndexFromHex(hiNeighbor);
                if (!kGrid.IsPositionValid(i2NeighborIndex)) continue;
                const GameCore::Map::Plot::Instance *pNeighborPlot =
                    m_pMap->GetPlot(GameCore::PlotCoord(i2NeighborIndex));
                if (pNeighborPlot->GetArea()->GetID() == nAreaID) mImpassibleNeighbors |= 1 << i;
            }
            const uint8 mChar = Math::count_bits_set(mImpassibleNeighbors);
            if (mChar > 4) {
                kGrid.SetValue(i2Curr, kPlotData);
                ++nMarked;
            }
        }
    }
    return nMarked;
}

} // namespace GameCore::Map::Region

namespace GameCore::Map::Region {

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

} // namespace GameCore::Map::Region
