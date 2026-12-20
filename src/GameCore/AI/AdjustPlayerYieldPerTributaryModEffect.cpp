#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.hpp"

#include "GameCore/AI/InfluenceAnalysis.hpp"
#include "GameCore/Player/Stats.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da000
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerTributaryModEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto data = std::make_unique<YieldChangeData>();
    data->m_multiplier = float(amount) * 0.01f;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data.release();
}

// Linux XP2 RVA 0x20da170
bool AdjustPlayerYieldPerTributaryModEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const YieldChangeData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != YieldTypes{-1} && analysis.Yield != data->m_yield) return true;
    const auto* stats = analysis.Player->GetStats();
    if (!stats) return true;
    const auto current = FixedPoint::FromRaw(stats->GetYield(int(data->m_yield), true));
    const int count = Simulation::InfluenceAnalysis::Tributaries(*analysis.Player);
    const auto amount = data->m_multiplier * current * FixedPoint{count};
    const auto income = ValueManager::NormalizeYields(amount, data->m_yield, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                               analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0880
AdjustPlayerYieldPerTributaryModEffect::YieldChangeData::YieldChangeData() = default;

// Linux XP2 RVA 0x20e29b0
AdjustPlayerYieldPerTributaryModEffect::YieldChangeData::~YieldChangeData() = default;

} // namespace GameCore::AI
