#pragma once

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace Simulation::PillageAnalysis {

template<class Count>
void Analyze(GameCore::AI::GameModifierAnalysis& analysis, int amount, Count count) {
    using namespace GameCore;
    const auto& player = *analysis.Player;
    if (!player.external_targets) throw std::logic_error("military policy analysis needs the active targets");
    const auto& knowledge = player.GetTargets().GetKnowledgeBase();
    const Movement::Relations* wars = GameCore::AI::DiplomaticRelationsFor(player);
    if (!wars) wars = knowledge.relations;
    const auto* map = player.game->map_instance;
    unsigned plunder = 0;
    for (const auto& known : knowledge.GetKnownCities()) {
        const int owner = int(known.GetOwner());
        if (!wars) throw std::logic_error("pillage valuation needs war relations");
        if (!wars->IsAtWar(player.GetID(), owner)) continue;
        if (!map) throw std::logic_error("pillage valuation needs the active map");
        if (const auto* city = GameCore::City::CManager::GetCity(known.GetId(), map->GetImprovementBuilder()))
            plunder += count(*city, *map);
    }
    const FixedPoint income{float(amount) * (float(int(plunder)) * 0.2f) * 0.01f};
    const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    const auto value = GameCore::AI::ValueManager::NormalizeYields(income, gold, &player);
    const auto discounted = GameCore::AI::ValueManager::DiscountFixedAmount(value, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    YieldAnalysis::Accumulate(analysis, discounted.AsInt());
}

} // namespace Simulation::PillageAnalysis
