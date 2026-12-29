#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
namespace GameCore::Map {
inline uint River::Instance::GetNumFloods() const {
    return m_aFloods.size();
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::FloodPeriodVector & River::Instance::GetFloodPeriods() const {
    return m_floodPeriodsBySeverity;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexVector & River::Instance::GetPlots() const {
    return m_aPlotIndices;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexVector & River::Instance::GetFloodplains() const {
    return m_aFloodplainIndices;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexPairVector & River::Instance::GetEdges() const {
    return m_aRiverEdgeList;
}
}

namespace GameCore::Map::River {
inline bool Instance::IsPlotFloodable(int plotIndex) const {
    if (!IsFloodable()) return false;
    auto it = m_aFloodplainIndices.begin();
    const auto end = m_aFloodplainIndices.end();
    for (; it != end && *it != plotIndex; ++it) {}
    return it != m_aFloodplainIndices.end();
}
}
namespace GameCore::Map {
inline GameCore::Map::River::PlotIndexVector & River::Instance::EditPlots() {
    return m_aPlotIndices;
}
}
namespace GameCore::Map {
inline int River::Instance::GetEdgeCount() const {
    return m_aRiverEdgeList.size();
}
}

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
namespace GameCore::Map::River {
inline bool Instance::IsEdgeInRiver(int iPlotIndex, DirectionTypes eDirection) const {
    return IsEdgeInRiver(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}
}
namespace GameCore::Map::River {
inline bool Instance::InsertEdge(int iPlotIndex, DirectionTypes eDirection, int iIndex) {
    return InsertEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iIndex);
}
}
namespace GameCore::Map::River {
inline bool Instance::RemoveEdge(int iPlotIndex, DirectionTypes eDirection) {
    return RemoveEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}
}
