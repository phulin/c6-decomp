#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPolicyHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4016, 0x33, 0) PolicyHousingData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20ca910
bool AdjustPolicyHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyHousingData*>(baseData);
    if (!data || !analysis.City) return false;
    const auto& city = *analysis.City;
    // XP2 passes the signed comparison result as the housing increment.
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.GetPopulation(), data->m_amount > 0,
        analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
