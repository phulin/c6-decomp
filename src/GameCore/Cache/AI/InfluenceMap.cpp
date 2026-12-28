#include "GameCore/Functions.hpp"
#include "Types/VectorLifetime.inl"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Cache/AI/InfluenceMap.cpp.h"



namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x27086f0
InfluenceMap::InfluenceMap(GameCore::Cache::Player::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2708890
int InfluenceMap::Find(uint index) const {
    return index < m_influence.size() ? m_influence[index] : -1;
}



} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {


// Linux XP2 RVA 0x2708820
void InfluenceMap::Update(const GameCore::Cache::AI::InfluenceMap::ShortArray & kArray) {
    m_influence = kArray;
}

} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {
InfluenceMap::~InfluenceMap() = default;
}

void GameCore::Cache::AI::InfluenceMap::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x27088d0
int InfluenceMap::Find(GameCore::PlotCoord plot) const {
    return 0;
}

} // namespace GameCore::Cache::AI
