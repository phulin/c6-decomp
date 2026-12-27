#pragma once
#include "GameCore/AI/UnitInfluenceJob.hpp"
#include "GameCore/AI/UnitInfluenceJob.inl"
namespace GameCore::AI {
inline UnitInfluenceJob::UnitInfluenceJob() {
    m_pkInfluenceLock = nullptr;
    m_paUnits = nullptr;
    m_paAvailableUnits = nullptr;
    m_paInfluence = nullptr;
}
}
