#include "GameCore/AI/AdjustImprovementHousingEffect.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6c40
GameEffectAnalysis::AnalysisData* AdjustImprovementHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    if (!amount) return nullptr;
    auto* data = new ImprovementHousingData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c6d30
bool AdjustImprovementHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City || !analysis.Player) return false;
    const int amount = static_cast<const ImprovementHousingData*>(baseData)->m_amount;
    const auto& city = *analysis.City;
    if (!city.m_pCityBuildAI) return false;
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.city.GetPopulation(), amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

// Linux XP2 RVA 0x20de890
AdjustImprovementHousingEffect::ImprovementHousingData::ImprovementHousingData() = default;

// Linux XP2 RVA 0x20e1530
AdjustImprovementHousingEffect::ImprovementHousingData::~ImprovementHousingData() = default;

} // namespace GameCore::AI
