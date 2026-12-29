#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
namespace GameCore::Cache::AI {
inline uint InfluenceMap::NumCells() const {
    return m_influence.size();
}
}
