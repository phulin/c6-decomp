#include "GameCore/AI/AdjustDistrictProductionEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d85d0
GameEffectAnalysis::AnalysisData* AdjustDistrictProductionEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || district == UINT32_MAX) return nullptr;
    auto data = std::make_unique<DistrictProductionData>();
    data->ProductionModifier = amount;
    data->DistrictType = DistrictTypes(int(district));
    return data.release();
}

// Linux XP2 RVA 0x20d8700
bool AdjustDistrictProductionEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictProductionData*>(baseData);
    if (!data) return false;
    if (!analysis.City || data->DistrictType == DistrictTypes{-1}) return true;
    const auto* districts = analysis.City->GetDistricts().production;
    if (!districts) return false;
    const auto* district = districts->GetDistrict(int(data->DistrictType), true);
    if (!district) return true;
    const auto production = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_PRODUCTION"));
    if (!district->yields || production == YieldTypes{-1}) return false;
    const int current = district->yields->GetYield(int(production));
    const int product = int(unsigned(current) * unsigned(data->ProductionModifier));
    const auto income = ValueManager::NormalizeYields(FixedPoint{float(product) * 0.01f},
                                                      production, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(income, FixedPoint{analysis.DiscountRate},
                                                              analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20e0630
AdjustDistrictProductionEffect::DistrictProductionData::DistrictProductionData() = default;

// Linux XP2 RVA 0x20e2850
AdjustDistrictProductionEffect::DistrictProductionData::~DistrictProductionData() = default;

} // namespace GameCore::AI
