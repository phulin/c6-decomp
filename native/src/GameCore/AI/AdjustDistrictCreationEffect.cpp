#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustDistrictCreationEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c6df0
GameEffectAnalysis::AnalysisData* AdjustDistrictCreationEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DistrictCreationData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX || district == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        3152, 0x33, 0) DistrictCreationData;
    data->m_amount = amount;
    data->m_yield = YieldTypes(int(yield));
    data->m_district = DistrictTypes(int(district));
    data->m_improvement = ImprovementTypes(processor.GetDefinitionIndex("ImprovementType", Definitions::GetImprovementDefinitions(), UINT32_MAX));
    data->m_yieldFromAppeal = processor.GetBooleanValue("YieldBasedOnAppeal", true);
    data->m_replaceImprovement = processor.GetBooleanValue("MustReplaceImprovement", true);
    return data;
}

} // namespace GameCore::AI
