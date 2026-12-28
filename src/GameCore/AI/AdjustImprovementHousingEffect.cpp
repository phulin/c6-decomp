#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustImprovementHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustImprovementHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6c40
GameEffectAnalysis::AnalysisData* AdjustImprovementHousingEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    ImprovementHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            3116, 0x33, 0) ImprovementHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20c6d30
bool AdjustImprovementHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const ImprovementHousingData*>(baseData);
    if (!data || !analysis.Player || !analysis.City) return false;
    analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
        analysis.City->GetCityBuildAI(), analysis.City->GetGrowth(), analysis.DiscountRate,
        analysis.City->GetPopulation(), data->m_amount, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI
