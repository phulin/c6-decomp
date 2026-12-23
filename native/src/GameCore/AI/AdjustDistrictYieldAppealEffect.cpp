#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictYieldAppealEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c5770
GameEffectAnalysis::AnalysisData* AdjustDistrictYieldAppealEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("YieldChange", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const int requiredAppeal = processor.GetNumericValue("RequiredAppeal", 0).AsInt();
    if (!amount || yield == UINT32_MAX) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        2758, 0x33, 0) YieldModifierData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_requiredAppeal = requiredAppeal;
    return data;
}

} // namespace GameCore::AI
