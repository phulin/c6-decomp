#include <cstring>
#include "Types/VectorLifetime.inl"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Cache/AI/InfluenceMap.hpp"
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
