#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.parts/UnitInfluenceJob.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.parts/UnitInfluenceJob.inl"
namespace GameCore::AI {
inline UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}
}
