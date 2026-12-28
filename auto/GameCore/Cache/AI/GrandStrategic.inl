#pragma once
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
inline void GameCore::Cache::AI::GrandStrategic::Uninitialize() {
}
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
