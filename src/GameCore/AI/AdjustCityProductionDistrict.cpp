#include "GameCore/AI/AdjustCityProductionDistrict.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c1c00
GameEffectAnalysis::AnalysisData* AdjustCityProductionDistrict::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new ProductionChange;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c1cf0
bool AdjustCityProductionDistrict::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City && !analysis.DistrictInstance) return true;
    const int amount = static_cast<const ProductionChange*>(baseData)->m_amount;
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    const auto income = ValueManager::NormalizeYields(FixedPoint{float(amount) * 0.25f}, production, nullptr);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20dde10
AdjustCityProductionDistrict::ProductionChange::ProductionChange() = default;

// Linux XP2 RVA 0x20e10d0
AdjustCityProductionDistrict::ProductionChange::~ProductionChange() = default;

} // namespace GameCore::AI
