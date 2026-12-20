#include "GameCore/AI/AdjustTradeRouteDestinationAllyEffect.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9920
GameEffectAnalysis::AnalysisData* AdjustTradeRouteDestinationAllyEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &TradeData::m_amount, &TradeData::m_Yield);
}

// Linux XP2 RVA 0x20d9a50
bool AdjustTradeRouteDestinationAllyEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    const auto* player = analysis.Player;
    if (!player || (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_Yield)) return true;
    const auto* components = player->game ? player->game->components : nullptr;
    const auto* manager = components ? GameCore::Trade::Manager::Get(*components) : nullptr;
    const auto* upkeep = player->active_upkeep();
    if (!manager && upkeep && upkeep->trade) manager = &upkeep->trade->manager;
    const auto* cities = player->GetCities();
    if (!cities) return false;
    for (const auto& [slot, city] : cities->GetList()) {
        if (!manager) return false;
        // Linux XP2 RVA 0x20dd000
        const auto visit = [&](const GameCore::Trade::Route& route) {
            const auto* endpoint = manager->FindCityTrade(route.GetOriginCity());
            if (!endpoint) throw std::logic_error("missing trade route endpoint");
            const int owner = endpoint->CityKey().owner;
            if (owner == player->GetID()) return;
            const auto* diplomacy = player->GetDiplomacy();
            const auto* relations = components ? Game::DiplomaticRelations::Get(*components) : nullptr;
            if (!relations && player->game && player->game->player_lifecycle.diplomacy)
                relations = &player->game->player_lifecycle.diplomacy->contacts.relations;
            if (!diplomacy || !relations) throw std::logic_error("missing trade alliance state");
            if (!diplomacy->HasAllied(owner, *relations)) return;
            const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_amount}, data->m_Yield, player);
            const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                                       analysis.StartTurn, analysis.TimeHorizon);
            Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
        };
        manager->IterateIncomingRoutes(city.key, visit);
    }
    return true;
}

// Linux XP2 RVA 0x20e07a0
AdjustTradeRouteDestinationAllyEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e2950
AdjustTradeRouteDestinationAllyEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
