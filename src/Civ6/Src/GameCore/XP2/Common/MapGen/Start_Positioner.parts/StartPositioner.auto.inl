#pragma once
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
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
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"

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
