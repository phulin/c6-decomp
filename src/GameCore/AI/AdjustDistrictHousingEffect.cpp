#include "GameCore/AI/AdjustDistrictHousingEffect.hpp"

#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c55b0
GameEffectAnalysis::AnalysisData* AdjustDistrictHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto data = std::make_unique<DistrictHousingData>();
    data->m_amount = amount;
    return data.release();
}

// Linux XP2 RVA 0x20c56a0
bool AdjustDistrictHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictHousingData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player || !analysis.City->m_pCityBuildAI) return false;
    const auto& ai = analysis.City->GetCityBuildAI();
    const auto& growth = analysis.City->GetGrowth();
    const auto value = ValueManager::HousingModifierValue(ai, growth, FixedPoint{analysis.DiscountRate},
        analysis.City->city.GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

// Linux XP2 RVA 0x20de5f0
AdjustDistrictHousingEffect::DistrictHousingData::DistrictHousingData() = default;

// Linux XP2 RVA 0x20e13f0
AdjustDistrictHousingEffect::DistrictHousingData::~DistrictHousingData() = default;

} // namespace GameCore::AI
