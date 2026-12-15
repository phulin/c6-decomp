#include "GameCore/AI/AdjustPlayerTradeRouteForeignEffect.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20daaa0
GameEffectAnalysis::AnalysisData* AdjustPlayerTradeRouteForeignEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::Initialize(arguments, &TradeData::m_Amount, &TradeData::m_Yield);
}

// Linux XP2 RVA 0x20dabd0
bool AdjustPlayerTradeRouteForeignEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const TradeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* trade = analysis.Player->GetTrade();
    if (!trade) return true;
    const int amount = int(unsigned(trade->GetOutgoingRouteCapacity()) * unsigned(data->m_Amount));
    Simulation::YieldAnalysis::AddStream(analysis, FixedPoint{amount}, data->m_Yield, analysis.Player);
    return true;
}

// Linux XP2 RVA 0x20e0940
AdjustPlayerTradeRouteForeignEffect::TradeData::TradeData() = default;

// Linux XP2 RVA 0x20e2a30
AdjustPlayerTradeRouteForeignEffect::TradeData::~TradeData() = default;

} // namespace GameCore::AI
