#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityGreatPersonEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c0de0
GameEffectAnalysis::AnalysisData* AdjustCityGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        1361, 0x33, 0) GreatPersonData;
    // XP2 applies the percentage conversion twice before Q8 assignment.
    data->m_percentIncrease = amount * 0.01f;
    return data;
}

// Linux XP2 RVA 0x20c0f30
bool AdjustCityGreatPersonEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData || !analysis.Player || !analysis.City) return false;
    const auto increase = static_cast<const GreatPersonData*>(baseData)->m_percentIncrease;
    for (const auto& row : Definitions::GetGreatPersonClassDefinitions()) {
        const auto* ref = row->GetPseudoYieldReference();
        if (!ref || ref->GetCollectionIndex() == UINT32_MAX) continue;
        const auto yield = PseudoYieldTypes(int(ref->GetCollectionIndex()));
        const auto amount = analysis.City->GetCityBuildAI().GetCityPseudoYield(yield) * increase;
        const auto income = ValueManager::NormalizePseudoYields(amount, yield, analysis.Player, static_cast<PlayerTypes>(-1));
        // Each valid class replaces the score, including any earlier bonus.
        analysis.ExpectedBonusValue = ValueManager::DiscountTimedIncomeStream(
            income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon).AsInt();
    }
    return true;
}

} // namespace GameCore::AI
