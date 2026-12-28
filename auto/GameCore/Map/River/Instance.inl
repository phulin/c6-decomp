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
namespace GameCore::Map::River {
inline bool Instance::AddPlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it != m_aPlotIndices.end()) return false;
    m_aPlotIndices.push_back(iPlotIndex);
    return true;
}
}
namespace GameCore::Map::River {
inline bool Instance::RemovePlot(int iPlotIndex) {
    auto it = eastl::find(m_aPlotIndices.begin(), m_aPlotIndices.end(), iPlotIndex);
    if (it == m_aPlotIndices.end()) return false;
    m_aPlotIndices.erase(it);
    return true;
}
}
namespace GameCore::Map::River {
inline void Instance::SetFlooded(const Flood& kFlood) {
    m_aFloods.push_back(kFlood);
    if (Context::Globals::IsGenerating()) return;

    const auto& map = Map::GetInstance();
    for (const int plot : m_aFloodplainIndices) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x1c8fa8d7u),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(plot)),
            Reporting::Value(0x15808e44u, true),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()->GetPlayerVisibility()
                .GetVisibility(Context::Globals::GetLocalObserver()).GetRevealedState(plot))),
            Reporting::Value(0x892b274au, static_cast<int>(kFlood.m_bMitigated)));
    }
}
}
namespace GameCore::Map::River {
inline void Instance::DoTurn(int iCurrentTurn) {
    if (m_aFloods.empty()) return;
    const auto& flood = m_aFloods.back();
    if (flood.m_iTurn + flood.m_iDuration != iCurrentTurn) return;

    const auto& map = Map::GetInstance();
    for (const int plot : m_aFloodplainIndices) {
        Reporting::Event::Send(Reporting::Event::Type(0xfc5eac6eu, 0x1c8fa8d7u),
            Reporting::Value(0x8c468e3cu, map.GetPlotXY(plot)),
            Reporting::Value(0x15808e44u, false),
            Reporting::Value(0xf36f4928u, static_cast<int>(Context::Globals::GetMap()
                ->GetPlayerVisibility().GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(plot))));
    }
}
}
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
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
namespace GameCore::Map::River {
inline bool Instance::IsPlotInFloodplain(int iPlotIndex) const {
    return eastl::find(m_aFloodplainIndices.begin(), m_aFloodplainIndices.end(), iPlotIndex) != m_aFloodplainIndices.end();
}
}
