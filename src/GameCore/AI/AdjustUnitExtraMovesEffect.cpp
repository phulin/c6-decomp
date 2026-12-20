#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustUnitExtraMovesEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/GrandStrategic.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cd610
GameEffectAnalysis::AnalysisData* AdjustUnitExtraMovesEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<MoveData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20cd700
bool AdjustUnitExtraMovesEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const MoveData*>(baseData);
    if (!data) return false;
    if (!analysis.Unit || !analysis.Player) return true;
    const auto& moving = analysis.Player->GetUnits()->movement.units.at(analysis.Unit->GetID());
    FixedPoint income{};
    if (moving.GetMaxMoves() > 0) {
        const auto& production = analysis.Player->GetGrandStrategicAI().GetUnitProduction();
        const auto efficiency = production.GetUnitEfficiency(UnitTypes(analysis.Unit->GetType()));
        income = efficiency * FixedPoint{data->m_amount} / FixedPoint{moving.GetMaxMoves()};
    }
    const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto bonus = ValueManager::NormalizeYields(income, yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(bonus, FixedPoint{analysis.DiscountRate},
                                                               analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20def60
AdjustUnitExtraMovesEffect::MoveData::MoveData() = default;

// Linux XP2 RVA 0x20e19c0
AdjustUnitExtraMovesEffect::MoveData::~MoveData() = default;

} // namespace GameCore::AI
