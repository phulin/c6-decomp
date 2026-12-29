#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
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
