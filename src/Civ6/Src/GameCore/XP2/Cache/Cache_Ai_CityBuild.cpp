#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "au/GameCore/Cache/AI/CityBuild.cpp.h"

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
