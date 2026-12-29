#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildUnits() const {
    return m_kValues.m_kVariants.BuildUnitHashes;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuilderIndices() const {
    return m_kValues.m_kVariants.BuilderStartingIndices;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovementScores() const {
    return m_kValues.m_kVariants.BestImprovementScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovements() const {
    return m_kValues.m_kVariants.BestImprovementHashes;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetRecommendedImprovementSpots() const {
    return m_kValues.m_kVariants.BestImprovementSpots;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildRecommendationScores() const {
    return m_kValues.m_kVariants.BuildRecommendationScores;
}
}
namespace GameCore::Cache::AI {
inline const ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & CityBuild::GetBuildRecommendations() const {
    return m_kValues.m_kVariants.BuildRecommendationHashes;
}
}
inline void GameCore::Cache::AI::CityBuild::Uninitialize() {
}
