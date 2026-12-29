#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
