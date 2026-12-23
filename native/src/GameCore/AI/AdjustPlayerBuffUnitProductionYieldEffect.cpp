#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerBuffUnitProductionYieldEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d38f0
GameEffectAnalysis::AnalysisData* AdjustPlayerBuffUnitProductionYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6402, 0x33, 0) ProductionYieldData;
    data->yieldType = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    data->m_amount = amount;
    return data;
}

} // namespace GameCore::AI
