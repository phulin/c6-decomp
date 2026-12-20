#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustAllianceScienceEffect.hpp"

#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20dc1c0
GameEffectAnalysis::AnalysisData* AdjustAllianceScienceEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    return Simulation::YieldAnalysis::InitializeAmount(arguments, &AllianceScienceData::m_Amount);
}

// Linux XP2 RVA 0x20dc2b0
bool AdjustAllianceScienceEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AllianceScienceData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto yield = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE"));
    const auto income = ValueManager::NormalizeYields(FixedPoint{data->m_Amount}, yield, analysis.Player) * FixedPoint{0.5f};
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0b80
AdjustAllianceScienceEffect::AllianceScienceData::AllianceScienceData() = default;

// Linux XP2 RVA 0x20e2b50
AdjustAllianceScienceEffect::AllianceScienceData::~AllianceScienceData() = default;

} // namespace GameCore::AI
