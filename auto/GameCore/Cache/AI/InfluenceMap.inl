#pragma once
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
namespace GameCore::Cache::AI {
inline uint InfluenceMap::NumCells() const {
    return m_influence.size();
}
}
