#include "EASTL/sort.h"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Landmass/Container.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/StartPosInfo.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0e820
void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool major) {
    SubdivideRegion(region, major);
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0cf00
StartPositioner::~StartPositioner() = default;

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2ccd700
int StartPositioner::GetOceanStartTile(int iIndex) const {
    return m_aOceanStartTiles[iIndex];
}

// Linux XP2 RVA 0x2ccd690
GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMajorStartRegions() {
    return m_MajorStartRegions;
}

// Linux XP2 RVA 0x2ccd6c0
GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMinorStartRegions() {
    return m_MinorStartRegions;
}

// Linux XP2 RVA 0x29fb750
const GameCore::Map::StartPositioner::StartPosMap & StartPositioner::GetStartPositions() const {
    return m_StartPositions;
}

} // namespace GameCore::Map

namespace GameCore::Map {

int ms_iGoldExchangeRate = -1;
int ms_iBonusResourceFertility = -1;
int ms_iCoastFertility = -1;
int ms_iFreshWaterFertility = -1;
int ms_iLuxuryResourceFertility = -1;
int ms_iMountainAdjacentFertility = -1;
int ms_iNaturalWonderAdjacentFertility = -1;
int ms_iRiverFertility = -1;
int ms_iSnowIceFertility = -1;
int ms_iStrategicResourceFertility = -1;
int ms_iStrategicResourceAdditional = -1;
int ms_iStrategicResourceRange = -1;
FeatureTypes ms_eIce = FeatureTypes{-1};
int ms_numYields = 0;
TerrainTypes ms_eTERRAIN_SNOW = TerrainTypes{-1};
TerrainTypes ms_eTERRAIN_SNOW_HILLS = TerrainTypes{-1};
TerrainTypes ms_eTERRAIN_SNOW_MOUNTAIN = TerrainTypes{-1};

// Linux XP2 RVA 0x2d0cd10
StartPositioner::StartPositioner(Map::Instance* map) : m_map(map) {
    Uninitialize();
}

// Linux XP2 RVA 0x2d0e160
unsigned StartPositioner::GetTotalMajorRegionFertility() const {
    unsigned total = 0;
    for (const auto& region : m_MajorStartRegions) total += region.GetFertility();
    return total;
}

// Linux XP2 RVA 0x2d0cde0
void StartPositioner::Uninitialize() {
    m_iNumMajorCivs = m_iNumMinorCivs = 0;
    m_ContinentInfo.clear();
    m_MajorStartRegions.clear();
    m_MinorStartRegions.clear();
    m_StartPositions.clear();
    m_aOceanStartTiles.clear();
    ms_iGoldExchangeRate = -1;
    ms_iBonusResourceFertility = -1;
    ms_iCoastFertility = -1;
    ms_iFreshWaterFertility = -1;
    ms_iLuxuryResourceFertility = -1;
    ms_iMountainAdjacentFertility = -1;
    ms_iNaturalWonderAdjacentFertility = -1;
    ms_iRiverFertility = -1;
    ms_iSnowIceFertility = -1;
    ms_iStrategicResourceFertility = -1;
    ms_iStrategicResourceAdditional = -1;
    ms_iStrategicResourceRange = -1;
    ms_eIce = FeatureTypes{-1};
    ms_numYields = 0;
    ms_eTERRAIN_SNOW = TerrainTypes{-1};
    ms_eTERRAIN_SNOW_HILLS = TerrainTypes{-1};
    ms_eTERRAIN_SNOW_MOUNTAIN = TerrainTypes{-1};
}

// Linux XP2 RVA 0x2d0da20
void StartPositioner::MarkMajorRegionUsed(int iIndex) {
    m_MajorStartRegions[iIndex].SetUsed(true);
}

// Linux XP2 RVA 0x2d0e110
unsigned int StartPositioner::GetTotalMapFertility() const {
    unsigned total = 0;
    for (const auto& area : m_ContinentInfo) total += area.m_uiFertility;
    return total;
}

// Linux XP2 RVA 0x2d0e1b0
int StartPositioner::GetNumDivisionsPlanned(bool bMajor) const {
    unsigned total = 0;
    if (bMajor) {
        for (const auto& region : m_MajorStartRegions) total += region.GetNumDivisions();
    } else {
        for (const auto& region : m_MinorStartRegions) total += region.GetNumDivisions();
    }
    return int(total);
}

// Linux XP2 RVA 0x2d0f550
GameCore::Map::StartPosInfo StartPositioner::GetStartPosInfo(int iPlot) const {
    const auto found = m_StartPositions.find(iPlot);
    return found != m_StartPositions.end() ? found->second : StartPosInfo::None();
}

// Linux XP2 RVA 0x2d0f5b0
GameCore::Map::StartPosType StartPositioner::GetStartPosType(int iPlot) const {
    const auto found = m_StartPositions.find(iPlot);
    return found != m_StartPositions.end() ? found->second.m_eType : StartPosType::NONE;
}

// Linux XP2 RVA 0x2d0d1d0
void StartPositioner::ComputeTileFertilityValues() {
    auto& map = Map::EditInstance();
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        const auto* plot = map.EditPlotUnchecked(i);
        const auto continent = plot->GetContinentType();
        if (continent == ContinentTypes{-1}) continue;
        const auto fertility = GetPlotFertility(plot, -1, false);
        // XP2 changes a copy before recording the persistent area data.
        auto continents = map.GetContinents();
        // Linux XP2 RVA 0x2d113b0
        auto match = eastl::find_if(continents.begin(), continents.end(), [&](const Continent::Instance& row) {
            return continent == row.GetContinentType();
        });
        match->ChangePlotCount(1);
        match->ChangeFertility(fertility);
        AddAreaInfo(plot, fertility);
    }
    // Linux XP2 RVA 0x2d11850
    eastl::sort(m_ContinentInfo.begin(), m_ContinentInfo.end(), [](const GameCore::ContinentStartInfo& a, const GameCore::ContinentStartInfo& b) {
        return a.m_uiFertility > b.m_uiFertility;
    });
}

// Linux XP2 RVA 0x2d0d750
void StartPositioner::RecomputeRegionFertility() {
    auto& map = Map::EditInstance();
    for (auto& region : m_MinorStartRegions) {
        unsigned fertility = 0;
        for (int i = 0; i < map.GetPlotCount(); ++i) {
            const auto* plot = map.GetPlotUnchecked(i);
            const auto* landmass = plot->GetLandmass();
            if (region.GetContinentType() != plot->GetContinentType() ||
                region.GetLandmassID() != landmass->GetID() ||
                region.GetBoundaries().m_iNorthEdge < plot->GetY() ||
                region.GetBoundaries().m_iSouthEdge > plot->GetY() ||
                region.GetBoundaries().m_iEastEdge < plot->GetX() ||
                region.GetBoundaries().m_iWestEdge > plot->GetX()) continue;
            fertility += GetPlotFertility(plot, -1, true);
        }
        region.SetFertility(fertility);
    }
}

// Linux XP2 RVA 0x2d0d3e0
void StartPositioner::CreateMajorRegions(unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, int iLargestLandmass) {
    for (const auto& area : m_ContinentInfo) {
        if (area.m_uiFertility < uiMinMinorCivFertility) continue;
        if (area.m_uiFertility >= uiMinMajorCivFertility &&
            (iLargestLandmass == -1 || area.m_iLandmassID == iLargestLandmass)) {
            GameCore::Map::StartRegion::Instance region;
            region.ChangePlotCount(area.m_iPlotCount);
            region.SetContinentType(area.m_eContinent);
            region.SetLandmassID(area.m_iLandmassID);
            region.SetFertility(area.m_uiFertility);
            region.SetBoundaries(area.m_Boundaries);
            m_MajorStartRegions.push_back(region);
        } else {
            GameCore::Map::StartRegion::Instance region;
            region.ChangePlotCount(area.m_iPlotCount);
            region.SetContinentType(area.m_eContinent);
            region.SetLandmassID(area.m_iLandmassID);
            region.SetFertility(area.m_uiFertility);
            region.SetBoundaries(area.m_Boundaries);
            m_MinorStartRegions.push_back(region);
        }
    }
}

// Linux XP2 RVA 0x2d0d540
void StartPositioner::ComputeNumMajorDivisionsNeeded(int iMajorRegionsNeeded) {
    while (!m_MajorStartRegions.empty() && GetNumDivisionsPlanned(true) < iMajorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12040
        eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MajorStartRegions[0].ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0d5c0
void StartPositioner::DivideMajorRegions() {
    auto regions = m_MajorStartRegions;
    m_MajorStartRegions.clear();
    for (auto& region : regions) DivideContinentIntoRegions(region, true);
}

// Linux XP2 RVA 0x2d0d140
void StartPositioner::DivideMapIntoMajorRegions(int iNumMajorCivs, unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, bool bStartLargestLandmassOnly) {
    Initialize();
    ComputeTileFertilityValues();
    CreateMajorRegions(uiMinMajorCivFertility, uiMinMinorCivFertility,
                       bStartLargestLandmassOnly ? FindLargestLandmass() : -1);
    m_iNumMajorCivs = iNumMajorCivs;
    ComputeNumMajorDivisionsNeeded(iNumMajorCivs);
    DivideMajorRegions();
    // Linux XP2 RVA 0x2d0fd80
    eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
        return a.GetFertility() > b.GetFertility();
    });
}

// Linux XP2 RVA 0x2d0d900
void StartPositioner::ComputeNumMinorDivisionsNeeded(int iMinorRegionsNeeded) {
    while (!m_MinorStartRegions.empty() && GetNumDivisionsPlanned(false) < iMinorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12940
        eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MinorStartRegions[0].ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0d980
void StartPositioner::DivideMinorRegions() {
    auto regions = m_MinorStartRegions;
    m_MinorStartRegions.clear();
    for (auto& region : regions) DivideContinentIntoRegions(region, false);
}

// Linux XP2 RVA 0x2d0d660
void StartPositioner::DivideMapIntoMinorRegions(int iNumMinorCivs) {
    for (auto region : m_MajorStartRegions) {
        region.SetUsed(false);
        region.SetNumDivisions(0);
        m_MinorStartRegions.push_back(region);
    }
    RecomputeRegionFertility();
    ComputeNumMinorDivisionsNeeded(iNumMinorCivs);
    DivideMinorRegions();
    // Linux XP2 RVA 0x2d10660
    eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
        return a.GetFertility() > b.GetFertility();
    });
}

// Linux XP2 RVA 0x2d0d310
int StartPositioner::FindLargestLandmass() const {
    int id = -1, largest = 0;
    for (const auto& land : Map::GetInstance().GetLandmasses().GetLandmasses()) {
        if (land.IsWater()) continue;
        const int count = land.GetPlotCount();
        if (count > largest) {
            id = land.GetID();
            largest = count;
        }
    }
    return id;
}

} // namespace GameCore::Map

namespace GameCore {

// Linux XP2 RVA 0x2d130f0
ContinentStartInfo::ContinentStartInfo()
    : m_eContinent(ContinentTypes{-1}), m_iLandmassID(~0u), m_uiFertility(0), m_iPlotCount(0) {}

} // namespace GameCore
