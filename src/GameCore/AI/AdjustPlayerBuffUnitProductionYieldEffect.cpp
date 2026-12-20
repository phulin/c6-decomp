#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.hpp"

#include "GameCore/AI/WarEvaluation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d38f0
GameEffectAnalysis::AnalysisData* AdjustPlayerBuffUnitProductionYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<ProductionYieldData>();
    data->yieldType = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20d3a20
bool AdjustPlayerBuffUnitProductionYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ProductionYieldData*>(baseData);
    if (!data) return false;
    const auto yield = data->yieldType == YieldTypes{-1} ? analysis.Yield : data->yieldType;
    if (yield == YieldTypes{-1}) return false;
    const bool self = analysis.Player && analysis.Player->GetID() == int(analysis.Opponent);
    if ((data->m_amount > 0) != self) return true;
    const auto* target = analysis.Player;
    if (!self) {
        if (analysis.Player && !analysis.Player->game) return false;
        if (unsigned(analysis.Opponent) >= 64) return false;
        target = analysis.Player ? analysis.Player->game->GetPlayer(int(analysis.Opponent)) :
            &Context::Globals::GetPlayer(analysis.Opponent);
    }
    const auto* stats = target ? target->GetStats() : nullptr;
    if (!stats || unsigned(yield) >= stats->yields_q8.size()) return false;
    const auto rate = FixedPoint::FromRaw(stats->GetYield(int(yield), true));
    const auto change = rate.ScaleByPercentage(FixedPoint{data->m_amount}, nullptr);
    auto income = ValueManager::NormalizeYields(change, yield, analysis.Player);
    if (self) {
        income *= FixedPoint{0.5f};
    } else if (analysis.Player && Simulation::WarEvaluation::AtWar(*analysis.Player, int(analysis.Opponent),
                   Simulation::WarEvaluation::Relations(*analysis.Player))) {
        const auto* own = analysis.Player->GetStats();
        if (!own) return false;
        const bool gold = int(yield) != 2;
        income *= own->GetMilitaryStrength(-1, gold) > stats->GetMilitaryStrength(-1, gold)
            ? FixedPoint{2} : FixedPoint{0.25f};
    } else {
        income *= FixedPoint{0.33f};
    }
    const int bonus = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
        analysis.StartTurn, analysis.TimeHorizon).AsInt();
    if (self) Simulation::YieldAnalysis::Accumulate(analysis, bonus);
    else if (analysis.ExpectedBonusValue < bonus) analysis.ExpectedBonusValue = bonus;
    return true;
}

// Linux XP2 RVA 0x20dfda0
AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData::ProductionYieldData() = default;

// Linux XP2 RVA 0x20e1fc0
AdjustPlayerBuffUnitProductionYieldEffect::ProductionYieldData::~ProductionYieldData() = default;

} // namespace GameCore::AI
