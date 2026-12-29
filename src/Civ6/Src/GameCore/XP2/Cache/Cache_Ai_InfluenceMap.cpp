#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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

#include <cstring>
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "au/GameCore/Cache/AI/InfluenceMapUpdate.cpp.h"

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2708710
void InfluenceMap::Initialize(const GameCore::AI::InfluenceMap* pkSource) { Update(pkSource, false); }

// Linux XP2 RVA 0x2708720
void InfluenceMap::Update(const GameCore::AI::InfluenceMap* pkInfluenceMap, bool bSyncCheck) {
    if (bSyncCheck) {
        const uint uiCells = pkInfluenceMap->NumCells();
        ShortArray kBuffer;
        kBuffer.resize(uiCells);
        if (pkInfluenceMap->front() && kBuffer.size() == uiCells)
            std::memcpy(kBuffer.data(), pkInfluenceMap->front(), uiCells * sizeof(short));
    }
    const uint uiCells = pkInfluenceMap->NumCells();
    m_influence.resize(uiCells);
    if (const auto* pkSource = pkInfluenceMap->front())
        std::memcpy(m_influence.data(), pkSource, uiCells * sizeof(short));
}

// Linux XP2 RVA 0x2708830
void InfluenceMap::Fill(const GameCore::AI::InfluenceMap* pkInfluenceMap, ShortArray* pkBuffer) {
    const uint uiCells = pkInfluenceMap->NumCells();
    pkBuffer->resize(uiCells);
    if (pkInfluenceMap->front()) std::memcpy(pkBuffer->data(), pkInfluenceMap->front(), uiCells * sizeof(short));
}

} // namespace GameCore::Cache::AI
