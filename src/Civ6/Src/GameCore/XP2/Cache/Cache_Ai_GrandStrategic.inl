#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
namespace GameCore::Cache::AI {
inline const ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingScores() const {
    return m_kValues.m_kVariants.BestSettlingScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedSettlingSpots() const {
    return m_kValues.m_kVariants.BestSettlingSpots;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivicScores() const {
    return m_kValues.m_kVariants.BestCivicsScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedCivics() const {
    return m_kValues.m_kVariants.BestCivicsToResearch;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechScores() const {
    return m_kValues.m_kVariants.BestTechScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & GrandStrategic::GetRecommendedTechs() const {
    return m_kValues.m_kVariants.BestTechsToResearch;
}
}
