#include "GameCore/City/Instance.hpp"
#include "GameCore/AI/AdjustBuildingHousingEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3470
GameEffectAnalysis::AnalysisData* AdjustBuildingHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new HousingAdjustmentData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d3560
bool AdjustBuildingHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int amount = static_cast<const HousingAdjustmentData*>(baseData)->m_amount;
    const auto& city = *analysis.City;
    if (!city.m_pCityBuildAI) return false;
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.city.GetPopulation(), amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20dfd60
AdjustBuildingHousingEffect::HousingAdjustmentData::HousingAdjustmentData() = default;

// Linux XP2 RVA 0x20e1f80
AdjustBuildingHousingEffect::HousingAdjustmentData::~HousingAdjustmentData() = default;

} // namespace GameCore::AI
