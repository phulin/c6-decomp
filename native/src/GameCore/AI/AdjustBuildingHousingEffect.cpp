#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d3470
GameEffectAnalysis::AnalysisData* AdjustBuildingHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6313, 0x33, 0) HousingAdjustmentData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20d3560
bool AdjustBuildingHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int amount = static_cast<const HousingAdjustmentData*>(baseData)->m_amount;
    const auto& city = *analysis.City;
    const auto value = ValueManager::HousingModifierValue(city.GetCityBuildAI(), city.GetGrowth(),
        FixedPoint{analysis.DiscountRate}, city.GetPopulation(), amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(value.AsInt()));
    return true;
}

} // namespace GameCore::AI
