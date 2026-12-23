#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustBuildingYieldForDistrictEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bed20
GameEffectAnalysis::AnalysisData* AdjustBuildingYieldForDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto district = processor.GetDefinitionIndex("DistrictType", Definitions::GetDistrictDefinitions(), UINT32_MAX);
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (district == UINT32_MAX || yield == UINT32_MAX) return nullptr;
    const float amount = float(processor.GetNumericValue("Amount", 0).AsInt()) * 0.01f;
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        780, 0x33, 0) DistrictYieldData;
    data->m_amount = amount;
    data->m_district = DistrictTypes(int(district));
    data->m_yield = YieldTypes(int(yield));
    return data;
}

} // namespace GameCore::AI
