#include "GameCore/AI/AdjustPlayerTradeRouteFavorEffect.hpp"

#include "GameCore/AI/TradeAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca0f0
GameEffectAnalysis::AnalysisData* AdjustPlayerTradeRouteFavorEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &TradeData::m_amount);
}

// Linux XP2 RVA 0x20ca1e0
bool AdjustPlayerTradeRouteFavorEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    const auto* player = analysis.Player;
    if (!player || analysis.Opponent == PlayerTypes{-1} || player->GetID() == int(analysis.Opponent)) return true;
    const auto* routes = Simulation::TradeAnalysis::Routes(analysis);
    if (!routes) return false;
    const int count = Simulation::Diplomacy::CountOutgoingRoutesTo(*routes, player->GetID(), int(analysis.Opponent));
    const auto favor = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_FAVOR")};
    const auto income = ValueManager::NormalizePseudoYields(FixedPoint{count}, favor, player, PlayerTypes{-1});
    const auto value = ValueManager::DiscountTimedIncomeStream(income * FixedPoint{data->m_amount},
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20deb40
AdjustPlayerTradeRouteFavorEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e1710
AdjustPlayerTradeRouteFavorEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI

namespace Simulation::TradeAnalysis {

const GameCore::Trade::Manager* Routes(const GameCore::AI::GameModifierAnalysis& analysis) {
    if (analysis.Player) {
        const auto* game = analysis.Player->game;
        if (game && game->components)
            if (const auto* routes = GameCore::Trade::Manager::Get(*game->components)) return routes;
        const auto* upkeep = analysis.Player->active_upkeep();
        if (upkeep && upkeep->trade) return &upkeep->trade->manager;
    }
    return analysis.City && analysis.City->yields ? analysis.City->yields->trade_manager : nullptr;
}

} // namespace Simulation::TradeAnalysis
