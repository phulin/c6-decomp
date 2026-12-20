#include "GameCore/AI/RecommissionReactorEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/Game/Religion.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d16c0
GameEffectAnalysis::AnalysisData* RecommissionReactorEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20d16d0
bool RecommissionReactorEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.City || !analysis.Player) return true;
    const auto* game = analysis.Player->game;
    if (!game || !game->components) return false;
    const auto* fallout = Game::Fallout::Manager::Get(*game->components);
    const auto* events = Game::RandomEvents::Get(*game->components);
    const auto* religion = Game::Religion::Get(*game->components);
    if (!fallout || !events || !religion) return false;
    const auto chance = FixedPoint::FromRaw(fallout->GetChanceOfNuclearAccident(
        analysis.City, 1, events->events.definitions, events->world.GetRealism(), religion->rules)) * FixedPoint{0.01f};
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    const auto damage = chance * Simulation::AICities::ObservedCityValue(analysis, *known);
    const auto value = ValueManager::DiscountTimedIncomeStream(damage, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

} // namespace GameCore::AI
