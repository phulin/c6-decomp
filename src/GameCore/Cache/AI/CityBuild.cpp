#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "au/GameCore/Cache/AI/CityBuild.cpp.h"

// Linux XP2 RVA 0x2705db0
void GameCore::Cache::AI::CityBuild::Uninitialize() {
}

namespace GameCore::Cache::AI {

// Linux XP2 RVA 0x2705d70
CityBuild::CityBuild(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2705d90
void CityBuild::Initialize(const GameCore::AI::CityBuild * pkCityAi, bool) {
    Update(pkCityAi, false);
}

// Linux XP2 RVA 0x2705da0
void CityBuild::Update(const GameCore::AI::CityBuild * pkCityAi, bool) {
    Fill(pkCityAi, m_kValues);
}

// Linux XP2 RVA 0x2705e60
void CityBuild::Update(const GameCore::Cache::City::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kCityAi.m_kValues;
}















} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {


// Linux XP2 RVA 0x2705dc0
void CityBuild::Fill(const GameCore::AI::CityBuild * pkCityAi, GameCore::Cache::AI::CityBuild::Values & kValues) {
    if (!pkCityAi) return;
    auto& v = kValues.m_kVariants;
    v.CityID = pkCityAi->GetCity()->GetID();
    pkCityAi->GetBestImprovements(3, FixedPoint(0), v.BuildUnitHashes, v.BuilderStartingIndices,
                                  v.BestImprovementSpots, v.BestImprovementHashes, v.BestImprovementScores);
    pkCityAi->GetBestQueueItems(3, FixedPoint(0), v.BuildRecommendationHashes, v.BuildRecommendationScores);
}

} // namespace GameCore::Cache::AI

namespace GameCore::Cache::AI {
CityBuild::~CityBuild() = default;
}
