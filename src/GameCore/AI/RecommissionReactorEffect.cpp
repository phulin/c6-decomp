#include "FixedPointT.inl"
#include "GameCore/AI/RecommissionReactorEffect.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/RecommissionReactorEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d16c0
GameCore::AI::GameEffectAnalysis::AnalysisData * RecommissionReactorEffect::InitializeData(const GameEffects::ArgumentList &) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d16d0
bool RecommissionReactorEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;

    const FixedPoint reactorFailureChance =
        Game::Fallout::Manager::Get().GetChanceOfNuclearAccident(analysis.City, 1);
    const FixedPoint chancePerTurn = reactorFailureChance * FixedPoint{0.01f};
    const auto& knowledge = analysis.Player->GetTargets().GetKnowledgeBase();
    const auto* cityKnowledge = knowledge.GetKnownCity(analysis.City->GetComponentID());
    if (!cityKnowledge) return true;

    const FixedPoint cityValue = ValueManager::CityValue(*cityKnowledge, analysis.Player);
    const FixedPoint value = ValueManager::DiscountTimedIncomeStream(
        chancePerTurn * cityValue, FixedPoint{analysis.DiscountRate}, analysis.StartTurn,
        analysis.TimeHorizon);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI
