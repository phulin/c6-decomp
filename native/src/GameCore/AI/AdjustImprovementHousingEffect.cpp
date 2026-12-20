#include "GameCore/AI/AdjustImprovementHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6c40
GameEffectAnalysis::AnalysisData* AdjustImprovementHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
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
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.GetPopulation(), amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
