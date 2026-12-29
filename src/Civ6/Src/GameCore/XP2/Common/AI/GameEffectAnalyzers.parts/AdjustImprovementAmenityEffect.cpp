#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "au/GameCore/AI/AdjustImprovementAmenityEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6a30
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustImprovementAmenityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c6a40
bool AdjustImprovementAmenityEffect::Analyze(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData, GameCore::AI::AiMapChanges & changes) const {
    if (!analysis.Player || !analysis.City) return false;
    const auto bonus = ValueManager::AmenityValue(*analysis.Player, *analysis.City, 1,
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += bonus.AsInt();
    return true;
}

} // namespace GameCore::AI
