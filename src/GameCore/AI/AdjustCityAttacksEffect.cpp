#include "GameCore/AI/AdjustCityAttacksEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/CityDefenseAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bfc60
GameEffectAnalysis::AnalysisData* AdjustCityAttacksEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &CityAttacksData::m_amount);
}

// Linux XP2 RVA 0x20bfd50
bool AdjustCityAttacksEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* known = Simulation::AICities::KnownCity(analysis);
    if (!known) return true;
    if (!analysis.City->HasCityBuildAI() || (!analysis.City->yields && !analysis.City->GetCityBuildAI().yields))
        return false;
    auto value = Simulation::AICities::ObservedCityValue(analysis, *known) * FixedPoint{0.01f};
    if (analysis.City->GetCityBuildAI().IsUnderThreat()) {
        value *= FixedPoint{20};
    } else {
        const auto& player = *analysis.Player;
        const auto& knowledge = player.GetTargets().GetKnowledgeBase();
        const Simulation::Movement::Relations* wars = player.game ? DiplomaticRelationsFor(player) : nullptr;
        if (!wars) wars = knowledge.relations;
        int nearest = -1;
        for (const auto& city : knowledge.GetKnownCities()) {
            const int owner = int(city.GetOwner());
            if (owner == player.GetID()) continue;
            if (!wars || !player.game) return false;
            if (!player.game->GetPlayer(owner) || !player.game->turn_state(owner).IsAlive() ||
                !wars->IsAtWar(player.GetID(), owner)) continue;
            const auto* map = player.game->map_instance;
            if (!map) return false;
            const int distance = map->grid.GetPlotDistance(analysis.City->GetLocation(), city.GetLocation());
            if (nearest < 0 || distance < nearest) nearest = distance;
        }
        if (nearest > 0 && nearest < 20) value *= FixedPoint{20 - nearest};
    }
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20ddb80
AdjustCityAttacksEffect::CityAttacksData::CityAttacksData() = default;

// Linux XP2 RVA 0x20e0e70
AdjustCityAttacksEffect::CityAttacksData::~CityAttacksData() = default;

} // namespace GameCore::AI
