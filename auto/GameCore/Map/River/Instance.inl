#pragma once
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/InstanceDistrictValue.inl"
#include "Serialization/FieldStreams.inl"
#include "FixedPointT.inl"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/PlotCoordXY.inl"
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
inline bool Instance::IsFlooded(FloodInfo * pkFloodInfo) const {
    if (m_aFloods.empty()) return false;
    const int turn = Game::GetInstance().GetCurrentGameTurn();
    const auto& event = m_aFloods.back();
    const int end = static_cast<int>(static_cast<uint>(event.m_iTurn) + event.m_iDuration);
    if (end <= turn) return false;
    if (pkFloodInfo) *pkFloodInfo = event;
    return true;
}
}
namespace GameCore::Map::River {
inline int Instance::ValidatePlotInRiver(int iPlotIndex) const {
    auto it = m_aPlotIndices.begin();
    const auto end = m_aPlotIndices.end();
    for (; it != end; ++it)
        if (*it == iPlotIndex) return 1;
    return 0;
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
