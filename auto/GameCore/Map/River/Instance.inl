#pragma once
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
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
