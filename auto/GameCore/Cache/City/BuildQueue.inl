#pragma once
#include "GameCore/Cache/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueue.hpp"
namespace GameCore::Cache::City {
inline int BuildQueue::GetProductionYield() const {
    return m_kValues.m_iProductionYield;
}
}
namespace GameCore::Cache::City {
inline int BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitCorpsResourceCost[static_cast<int>(eUnit)];
}
}
namespace GameCore::Cache::City {
inline int BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    return m_kValues.m_aiUnitArmyResourceCost[static_cast<int>(eUnit)];
}
}
namespace GameCore::Cache::City {
inline int BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    const auto& plots = m_kValues.m_aiConstructionLoc;
    int count = 0;
    auto it = plots.begin();
    const auto end = plots.end();
    if (it != end) {
        do {
            if (*it == iPlotIndex) ++count;
            ++it;
        } while (it != end);
    }
    return count;
}
}
namespace GameCore::Cache::City {
inline uint BuildQueue::GetUnitListSize() const {
    return m_kValues.m_aiUnitProgress.size();
}
}
namespace GameCore::Cache::City {
inline void BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}
}
namespace GameCore::Cache::City {
inline void BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}
}
namespace GameCore::Cache::City {
inline void BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}
}
namespace GameCore::Cache::City {
inline void BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitCorpsResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}
}
namespace GameCore::Cache::City {
inline void BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    if (!pkBuffer) return;
    const auto& values = m_kValues.m_aiUnitArmyResourceCost;
    const uint count = values.size() > uiBufferSize ? uiBufferSize : values.size();
    if (count) std::memcpy(pkBuffer, values.data(), count * sizeof(*pkBuffer));
}
}
