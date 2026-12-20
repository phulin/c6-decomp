#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustPlotYieldEffect.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb200
GameEffectAnalysis::AnalysisData* AdjustPlotYieldEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto* data = new AdjustYieldData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    return data;
}

// Linux XP2 RVA 0x20cb330
bool AdjustPlotYieldEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Plot) return false;
    if (Simulation::TeleportOperations::IsImpassable(analysis.Plot->tile())) return true;
    const auto* data = static_cast<const AdjustYieldData*>(baseData);
    const FixedPoint rate{analysis.DiscountRate};
    const auto end = ValueManager::DiscountIncomeStream(FixedPoint{data->m_amount}, rate, analysis.TimeHorizon);
    const auto start = ValueManager::DiscountIncomeStream(FixedPoint{data->m_amount}, rate, analysis.StartTurn);
    const auto value = ValueManager::NormalizeYields((end - start) * FixedPoint{0.5f}, data->m_yield, nullptr);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20dec90
AdjustPlotYieldEffect::AdjustYieldData::AdjustYieldData() = default;

// Linux XP2 RVA 0x20e1830
AdjustPlotYieldEffect::AdjustYieldData::~AdjustYieldData() = default;

} // namespace GameCore::AI
