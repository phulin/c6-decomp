#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitPurchaseCostEffect.hpp"

#include "GameCore/Player/Instance.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cf820
GameEffectAnalysis::AnalysisData* AdjustUnitPurchaseCostEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &UnitPurchaseData::m_amount);
}

// Linux XP2 RVA 0x20cf910
bool AdjustUnitPurchaseCostEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const UnitPurchaseData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    const auto* treasury = analysis.Player->GetTreasury();
    const auto* upkeep = analysis.Player->active_upkeep();
    if (!treasury || !upkeep) return false;
    const auto balance = FixedPoint::FromRaw(treasury->GetGoldBalance()) * FixedPoint{0.25f};
    const auto income = FixedPoint::FromRaw(treasury->GetGoldYield(upkeep->gold)) * FixedPoint{0.25f};
    const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    const FixedPoint multiplier{data->m_amount}, rate{analysis.DiscountRate};
    auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(balance * multiplier, gold, analysis.Player), rate, analysis.StartTurn);
    value += ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizeYields(income * multiplier, gold, analysis.Player),
        rate, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20df360
AdjustUnitPurchaseCostEffect::UnitPurchaseData::UnitPurchaseData() = default;

// Linux XP2 RVA 0x20e1b60
AdjustUnitPurchaseCostEffect::UnitPurchaseData::~UnitPurchaseData() = default;

} // namespace GameCore::AI
