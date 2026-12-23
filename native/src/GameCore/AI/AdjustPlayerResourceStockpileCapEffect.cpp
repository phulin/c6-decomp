#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerResourceStockpileCapEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4130
GameEffectAnalysis::AnalysisData* AdjustPlayerResourceStockpileCapEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6563, 0x33, 0) StockpileData;
    data->m_amount = amount;
    data->m_resource = ResourceTypes(processor.GetDefinitionIndex("ResourceType",
        Definitions::GetResourceDefinitions(), UINT32_MAX));
    return data;
}

} // namespace GameCore::AI
