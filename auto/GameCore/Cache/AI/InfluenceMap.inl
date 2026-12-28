#pragma once
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
inline void GameCore::Cache::AI::InfluenceMap::Uninitialize() {
}
namespace GameCore::Cache::AI {
inline uint InfluenceMap::NumCells() const {
    return m_influence.size();
}
}
