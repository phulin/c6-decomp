#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustTradeRouteTourismEffect.hpp"

#include "GameCore/AI/TradeAnalysis.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20d9670
GameEffectAnalysis::AnalysisData* AdjustTradeRouteTourismEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &TradeData::m_amount);
}

// Linux XP2 RVA 0x20d9760
bool AdjustTradeRouteTourismEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    const auto* player = analysis.Player;
    if (!player) return true;
    if (!player->game) return false;
    const auto* upkeep = player->active_upkeep();
    const auto* routes = Simulation::TradeAnalysis::Routes(analysis);
    for (const int id : player->game->GetAliveMajorIDs()) {
        if (!routes) return false;
        if (!Simulation::Diplomacy::CountOutgoingRoutesTo(*routes, player->GetID(), id) &&
            !Simulation::Diplomacy::CountOutgoingRoutesTo(*routes, id, player->GetID())) continue;
        if (!upkeep || !upkeep->culture_turn.tourism) return false;
        const auto& world = *upkeep->culture_turn.tourism;
        const auto target = std::ranges::find(world.alive_majors, id, &Simulation::Civics::Major::id);
        if (target == world.alive_majors.end()) return false;
        auto other = *target;
        other.trade_route = true;
        const auto tourism = FixedPoint::FromRaw(player->GetCulture()->ComputeTourismOn(upkeep->civic_rules, world, other));
        const auto amount = tourism * FixedPoint{data->m_amount} * FixedPoint{0.01f};
        const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_TOURISM")};
        const auto normalized = ValueManager::NormalizePseudoYields(amount, yield, player, PlayerTypes{-1});
        const auto value = ValueManager::DiscountFixedAmount(normalized, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    }
    return true;
}

// Linux XP2 RVA 0x20e0780
AdjustTradeRouteTourismEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e2930
AdjustTradeRouteTourismEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
