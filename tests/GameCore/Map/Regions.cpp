#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Region_Container.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"

#include <cassert>
#include <utility>

using namespace GameCore::Map;

struct Starts : StartPositioner {
    Starts() : StartPositioner(nullptr) {}
    using StartPositioner::ComputeNumMajorDivisionsNeeded;
    using StartPositioner::ComputeNumMinorDivisionsNeeded;
    using StartPositioner::m_StartPositions;
    using StartPositioner::m_ContinentInfo;
    using StartPositioner::CreateMajorRegions;
};

int main() {
    RegionCell cell;
    assert(!cell.IsRegion() && !cell.IsChokePoint() && !cell.HasBeenPruned());
    for (int link : {2, 3, 3, 5, 1}) cell.LinkTo(link);
    cell.MakeChokePoint(2, 3);
    cell.MakeChokePoint(3, 5);
    cell.MakeChokePoint(5, 1);
    cell.ChangeChokePoint(2, 3);
    cell.ChangeChokePoint(1, 4);
    cell.RemoveLink(3);
    assert(cell.Order() == 3 && cell.GetLink(0) == 2 && cell.GetLink(1) == 4 && cell.GetLink(2) == 1);
    cell.MakeRegionNode();
    cell.MarkPruned();
    RegionCell moved;
    moved = std::move(cell);
    assert(moved.IsChokePoint() && moved.IsRegion() && moved.HasBeenPruned());
    assert(moved.Order() == 3 && moved.GetLink(1) == 4);
    moved.RemoveLink(4);
    assert(moved.Order() == 2 && moved.GetLink(1) == 1);

    MapAnalysis analysis;
    analysis.Initialize();
    analysis.Uninitialize();
    assert(analysis.GetChokePoints().empty() && analysis.GetChokePointLines().empty());

    FeaturePlots features(nullptr);
    assert(features.Initialize() && !features.GetLayoutIndex(0));
    const auto index = FeaturePlots::AllocateLayout();
    assert(index != 0);
    FeaturePlots::EditLayout(index)->Add(37);
    assert(features.Initialize() && features.GetLayoutIndex(index)->GetLowestPlotIndex() == 37);
    FeaturePlots::DeallocateLayout(index);
    assert(!features.GetLayoutIndex(index));
    features.Uninitialize();
    features.Uninitialize();

    Landmass::Container land(nullptr);
    auto* mass = land.Add();
    assert(mass == land.Get(mass->GetID()));
    mass->Initialize(mass->GetID(), false);
    assert(!mass->IsWater() && mass->GetCentroid().x == -1);
    mass->ChangeCentroid(GameCore::PlotCoord(13, -9));
    land.Add();
    assert(land.GetCountOfSize(0, false) == 2 && land.GetCountOfSize(0, true) == 1);
    assert(!land.GetCountOfSize(1, false));
    land.Remove(mass->GetID());
    assert(land.GetCountOfSize(0, false) == 1 && !land.GetCountOfSize(0, true));

    Region::Container regions(nullptr);
    auto* region = regions.Add();
    assert(regions.Get(region->GetID()) == region);
    region->ChangePlotCount(5);
    assert(regions.GetCountOfSize(5, true) == 1 && regions.GetCountOfSize(6, false) == 0);
    auto* point = regions.AddChokepoint();
    assert(regions.GetChokepoint(point->GetID()) == point);
    regions.Uninitialize();
    assert(regions.GetCount() == 0);

    Starts starts;
    GameCore::ContinentStartInfo area;
    area.m_iLandmassID = 7;
    area.m_uiFertility = 90;
    starts.m_ContinentInfo.push_back(area);
    area.m_iLandmassID = 8;
    starts.m_ContinentInfo.push_back(area);
    area.m_uiFertility = 19;
    starts.m_ContinentInfo.push_back(area);
    starts.CreateMajorRegions(90, 20, 7);
    assert(starts.GetTotalMapFertility() == 199);
    assert(starts.GetMajorStartRegions().size() == 1 && starts.GetMinorStartRegions().size() == 1);
    assert(starts.GetMajorStartRegions()[0].GetLandmassID() == 7);
    assert(starts.GetMinorStartRegions()[0].GetLandmassID() == 8);
    starts.Uninitialize();
    assert(starts.GetStartPosType(12) == StartPosType::NONE);
    assert(starts.GetStartPosInfo(12) == StartPosInfo::None());
    starts.m_StartPositions[12] = StartPosInfo::RandomMajor();
    assert(starts.GetStartPosInfo(12) == StartPosInfo::RandomMajor());
    assert(starts.GetStartPosType(12) == StartPosType::RANDOM_MAJOR);
    StartRegion::Instance start;
    start.SetChoppedEastEdge(true);
    start.SetNumDivisions(2);
    start.Initialize(7, true);
    assert(start.GetLandmassID() == 7 && !start.WasChoppedEastEdge());
    assert(start.GetNumDivisions() == 0 && start.GetFertility() == 0);
    start.SetFertility(90);
    starts.GetMajorStartRegions().push_back(start);
    start.SetFertility(40);
    starts.GetMajorStartRegions().push_back(start);
    starts.GetMinorStartRegions().push_back(start);
    starts.ComputeNumMajorDivisionsNeeded(3);
    starts.ComputeNumMinorDivisionsNeeded(1);
    assert(starts.GetNumDivisionsPlanned(true) == 3 && starts.GetNumDivisionsPlanned(false) == 1);
    assert(starts.GetMajorStartRegions()[0].GetFertility() == 40);
    assert(starts.GetMajorStartRegions()[0].GetNumDivisions() == 1);
    assert(starts.GetTotalMajorRegionFertility() == 130);
    starts.MarkMajorRegionUsed(0);
    starts.Uninitialize();
    assert(starts.GetMajorStartRegions().empty() && starts.GetMinorStartRegions().empty());
    assert(starts.GetStartPosType(12) == StartPosType::NONE && starts.GetTotalMapFertility() == 0);
}
