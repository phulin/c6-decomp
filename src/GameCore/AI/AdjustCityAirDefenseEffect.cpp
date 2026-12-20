#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/AdjustCityAirDefenseEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::AICities {

const GameCore::AI::CityKnowledge* KnownCity(const GameCore::AI::GameModifierAnalysis& analysis) {
    if (!analysis.City || !analysis.Player || !analysis.Player->external_targets) return nullptr;
    const auto id = analysis.City->GetComponentID();
    return analysis.Player->GetTargets().GetKnowledgeBase().GetKnownCity(
        GameCore::Player::CityID{GameCore::PlayerTypes{id.GetOwner()}, id.GetID()});
}

GameCore::FixedPoint ObservedCityValue(const GameCore::AI::GameModifierAnalysis& analysis,
                                      const GameCore::AI::CityKnowledge& known) {
    const auto& city = *analysis.City;
    const auto& build = city.GetCityBuildAI();
    const auto& rates = city.yields ? *city.yields : *build.yields;
    const auto* production = city.GetBuildQueue().effects.buildings;
    return rates.rules.defs.CityValue(known, analysis.Player, production ? production->definitions :
        std::span<const BuildingDefinition>{}, build.manager().roster().player.world.pressure);
}

} // namespace Simulation::AICities

namespace GameCore::AI {

// Linux XP2 RVA 0x20bf170
GameEffectAnalysis::AnalysisData* AdjustCityAirDefenseEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<AirDefenseData>();
    data->m_amount = FixedPoint{amount / 100};
    return data.release();
}

// Linux XP2 RVA 0x20bf2b0
bool AdjustCityAirDefenseEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    auto value = Simulation::AICities::ObservedCityValue(analysis, *known) * FixedPoint{0.01f};
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20dd9d0
AdjustCityAirDefenseEffect::AirDefenseData::AirDefenseData() = default;

// Linux XP2 RVA 0x20e0dd0
AdjustCityAirDefenseEffect::AirDefenseData::~AirDefenseData() = default;

} // namespace GameCore::AI
