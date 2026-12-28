#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPolicyHousingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPolicyHousingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20ca820
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPolicyHousingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    PolicyHousingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4016, 0x33, 0) PolicyHousingData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20ca910
bool AdjustPolicyHousingEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PolicyHousingData*>(baseData);
    if (!data || !analysis.City) return false;
    // XP2 passes the signed comparison result as the housing increment.
    analysis.ExpectedBonusValue += unsigned(ValueManager::HousingModifierValue(
        analysis.City->GetCityBuildAI(), analysis.City->GetGrowth(), analysis.DiscountRate,
        analysis.City->GetPopulation(), data->m_amount > 0, analysis.StartTurn, analysis.TimeHorizon).AsInt());
    return true;
}

} // namespace GameCore::AI
