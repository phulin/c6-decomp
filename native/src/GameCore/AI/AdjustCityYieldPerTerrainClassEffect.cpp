#include "GameCore/AI/AdjustCityYieldPerTerrainClassEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c4870
GameEffectAnalysis::AnalysisData* AdjustCityYieldPerTerrainClassEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto improvement = processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || improvement == UINT32_MAX) return nullptr;
    auto data = std::make_unique<YieldTerrainClassData>();
    data->m_amount = amount;
    data->m_yield = YieldTypes(yield);
    data->m_improvement = ImprovementTypes(improvement);
    return data.release();
}

} // namespace GameCore::AI
