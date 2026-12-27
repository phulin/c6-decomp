#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustDistrictHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c55b0
GameEffectAnalysis::AnalysisData* AdjustDistrictHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2717, 0x33, 0) DistrictHousingData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c56a0
bool AdjustDistrictHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DistrictHousingData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return false;
    const auto& ai = analysis.City->GetCityBuildAI();
    const auto& growth = analysis.City->GetGrowth();
    const auto value = ValueManager::HousingModifierValue(ai, growth, FixedPoint{analysis.DiscountRate},
        analysis.City->GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}

} // namespace GameCore::AI
