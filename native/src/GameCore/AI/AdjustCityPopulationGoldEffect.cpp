#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustCityPopulationGoldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4650
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustCityPopulationGoldEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2418, 0x33, 0) PopulationGoldData;
    data->m_amount = amount;
    return data;
}

// Linux XP2 RVA 0x20c4740
bool AdjustCityPopulationGoldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.City) return true;
    const int population = analysis.City->GetPopulation();
    // The zero-rate branch jumps to the add with population still in eax.
    if (analysis.DiscountRate == 0.0f) {
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned(population));
    } else {
        const int amount = static_cast<const PopulationGoldData*>(baseData)->m_amount;
        const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
        const auto stream = ValueManager::NormalizeYields(FixedPoint{int(unsigned(amount) * unsigned(population))}, gold, nullptr);
        const auto end = ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon);
        const auto start = ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
        analysis.ExpectedBonusValue = int(unsigned(analysis.ExpectedBonusValue) + unsigned((end - start).AsInt()));
    }
    return true;
}

} // namespace GameCore::AI
