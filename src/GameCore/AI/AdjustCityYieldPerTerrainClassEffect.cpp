#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4870
GameEffectAnalysis::AnalysisData* AdjustCityYieldPerTerrainClassEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto improvement = processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || improvement == UINT32_MAX) return nullptr;
    auto data = std::make_unique<YieldTerrainClassData>();
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    data->m_improvement = ImprovementTypes(improvement);
    return data.release();
}

// Linux XP2 RVA 0x20c49f0
bool AdjustCityYieldPerTerrainClassEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto& rules = map->GetImprovementYields();
    int bonus = rules.GetNumDifferentTerrainTypesForCities(int(analysis.Player->GetID()));
    // At zero discount XP2 adds the count directly, before multiplying by Amount.
    if (analysis.DiscountRate != 0.0f) {
        const auto* data = static_cast<const YieldTerrainClassData*>(baseData);
        const FixedPoint total{int(unsigned(bonus) * unsigned(data->m_amount))};
        const auto income = ValueManager::NormalizeYields(total, data->m_yield, nullptr);
        const FixedPoint rate{analysis.DiscountRate};
        const auto end = ValueManager::DiscountIncomeStream(income, rate, analysis.TimeHorizon);
        const auto start = ValueManager::DiscountIncomeStream(income, rate, analysis.StartTurn);
        bonus = (end - start).AsInt();
    }
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(bonus));
    return true;
}

// Linux XP2 RVA 0x20de3b0
AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData::YieldTerrainClassData() = default;

// Linux XP2 RVA 0x20e1310
AdjustCityYieldPerTerrainClassEffect::YieldTerrainClassData::~YieldTerrainClassData() = default;

} // namespace GameCore::AI
