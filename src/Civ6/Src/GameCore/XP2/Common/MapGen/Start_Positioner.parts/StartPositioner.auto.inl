#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.parts/Instance.inl"
#include "EASTL/sort.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "EASTL/algorithm.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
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
