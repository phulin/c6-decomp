#pragma once
#include "GameCore/Map/StartPositioner.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Map/StartRegion/Instance.inl"
#include "EASTL/sort.h"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
namespace GameCore::Map {
inline int StartPositioner::GetOceanStartTile(int iIndex) const {
    return m_aOceanStartTiles[iIndex];
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMajorStartRegions() {
    return m_MajorStartRegions;
}
}
namespace GameCore::Map {
inline GameCore::Map::StartRegion::StartRegionVector & StartPositioner::GetMinorStartRegions() {
    return m_MinorStartRegions;
}
}
namespace GameCore::Map {
inline const GameCore::Map::StartPositioner::StartPosMap & StartPositioner::GetStartPositions() const {
    return m_StartPositions;
}
}
namespace GameCore::Map {
inline void StartPositioner::ComputeNumMajorDivisionsNeeded(int iMajorRegionsNeeded) {
    while (!m_MajorStartRegions.empty() && GetNumDivisionsPlanned(true) < iMajorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12040
        eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MajorStartRegions[0].ChangeNumDivisions(1);
    }
}
}
namespace GameCore::Map {
inline void StartPositioner::ComputeNumMinorDivisionsNeeded(int iMinorRegionsNeeded) {
    while (!m_MinorStartRegions.empty() && GetNumDivisionsPlanned(false) < iMinorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12940
        eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MinorStartRegions[0].ChangeNumDivisions(1);
    }
}
}
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/TerrainAccess.inl"
#include "EASTL/algorithm.h"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Landmass/Container.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/StartPosInfo.hpp"
namespace GameCore::Map {
inline void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool major) {
    SubdivideRegion(region, major);
}
}
namespace GameCore::Map {
inline unsigned StartPositioner::GetTotalMajorRegionFertility() const {
    unsigned total = 0;
    for (const auto& region : m_MajorStartRegions) total += region.GetFertility();
    return total;
}
}
namespace GameCore::Map {
inline unsigned int StartPositioner::GetTotalMapFertility() const {
    unsigned total = 0;
    for (const auto& area : m_ContinentInfo) total += area.m_uiFertility;
    return total;
}
}
namespace GameCore::Map {
inline GameCore::Map::StartPosType StartPositioner::GetStartPosType(int iPlot) const {
    const auto found = m_StartPositions.find(iPlot);
    return found != m_StartPositions.end() ? found->second.m_eType : StartPosType::NONE;
}
}
namespace GameCore::Map {
inline int StartPositioner::GetRegionEdgePenalty(const GameCore::Map::Plot::Instance* pkPlot,
                                          int iMajorIndex) const {
    int iPenalty = 0;
    if (iMajorIndex < 0 || iMajorIndex > int(m_MajorStartRegions.size())) return iPenalty;
    GameCore::Map::StartRegion::Instance region = m_MajorStartRegions[iMajorIndex];
    const int x = (region.GetBoundaries().m_iEastEdge + region.GetBoundaries().m_iWestEdge) / 2;
    const int y = (region.GetBoundaries().m_iNorthEdge + region.GetBoundaries().m_iSouthEdge) / 2;
    GameCore::PlotCoord midpoint(x, y);
    if (midpoint.y == region.GetBoundaries().m_iNorthEdge ||
        midpoint.x == region.GetBoundaries().m_iEastEdge) return 100;
    const int dy = (10 * (pkPlot->GetY() - midpoint.y)) /
                   (region.GetBoundaries().m_iNorthEdge - midpoint.y);
    const int dx = (10 * (pkPlot->GetX() - midpoint.x)) /
                   (region.GetBoundaries().m_iEastEdge - midpoint.x);
    iPenalty = std::abs(dy) + std::abs(dx);
    return iPenalty;
}
}
namespace GameCore::Map {
inline int StartPositioner::GetTooCloseFertilityPenalty(const GameCore::Map::Plot::Instance* pkPlot,
                                                 int iMajorIndex) const {
    int zone = GameCore::Context::Globals::GetParameters()->START_DISTANCE_FERTILITY_EXCLUSION_ZONE();
    int maximum = 0;
    const StartPosMap& positions = GetStartPositions();
    for (const auto& start : positions) {
        const int startIndex = start.first;
        const GameCore::Map::IInstance& map = GameCore::Map::GetInstance();
        const int plotIndex = pkPlot->GetIndex();
        const int distance = map.GetPlotDistance(startIndex, plotIndex);
        if (iMajorIndex < 0 || iMajorIndex > int(m_MajorStartRegions.size())) zone /= 2;
        int iThisCivPenalty = 0;
        if (distance == zone + 2) iThisCivPenalty = 25;
        else if (distance == zone + 1) iThisCivPenalty = 50;
        else if (distance == zone) iThisCivPenalty = 75;
        else if (distance < zone) return 100;
        if (iThisCivPenalty > maximum) maximum = iThisCivPenalty;
    }
    return maximum;
}
}
namespace GameCore::Map {
inline void StartPositioner::ChopIntoThreeRegions(bool bTaller,
                                           GameCore::Map::StartRegion::Instance& kFirstRegion,
                                           GameCore::Map::StartRegion::Instance& kSecondRegion,
                                           GameCore::Map::StartRegion::Instance& kThirdRegion) {
    ChopIntoTwoRegions(bTaller, kFirstRegion, kSecondRegion, 33);
    ChopIntoTwoRegions(bTaller, kSecondRegion, kThirdRegion, 50);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionCount(GameCore::LeaderTypes eLeader) const {
    const GameCore::Map::StartPosInfo info(eLeader);
    return GetStartPositionCount(info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionByIndex(int iIndex, GameCore::LeaderTypes eLeader) const {
    const GameCore::Map::StartPosInfo info(eLeader);
    return GetStartPositionByIndex(iIndex, info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionCount(GameCore::CivilizationTypes eCiv) const {
    const GameCore::Map::StartPosInfo info(eCiv);
    return GetStartPositionCount(info);
}
}
namespace GameCore::Map {
inline int StartPositioner::GetStartPositionByIndex(int iIndex, GameCore::CivilizationTypes eCiv) const {
    const GameCore::Map::StartPosInfo info(eCiv);
    return GetStartPositionByIndex(iIndex, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::PlayerTypes ePlayer) {
    const GameCore::Map::StartPosInfo info(ePlayer);
    SetStartPosition(iPlot, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::LeaderTypes eLeader) {
    const GameCore::Map::StartPosInfo info(eLeader);
    SetStartPosition(iPlot, info);
}
}
namespace GameCore::Map {
inline void StartPositioner::SetStartPosition(int iPlot, GameCore::CivilizationTypes eCiv) {
    const GameCore::Map::StartPosInfo info(eCiv);
    SetStartPosition(iPlot, info);
}
}
