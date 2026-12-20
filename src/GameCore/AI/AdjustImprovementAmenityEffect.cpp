#include "GameCore/AI/AdjustImprovementAmenityEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"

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
    if (bonus.raw == Simulation::AICities::invalid_value) return false;
    analysis.ExpectedBonusValue = static_cast<int>(static_cast<unsigned>(analysis.ExpectedBonusValue) + bonus.AsInt());
    return true;
}

} // namespace GameCore::AI
