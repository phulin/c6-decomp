#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantCityYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4b70
GameEffectAnalysis::AnalysisData* GrantCityYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    GrantCityYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("UnitProductionPercent", 0).AsInt();
    if (amount <= 0) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6760, 0x33, 0) GrantCityYieldData;
    data->m_unitCostPercentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}

} // namespace GameCore::AI
