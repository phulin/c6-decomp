#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantFreeResourceExtractionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d51c0
GameEffectAnalysis::AnalysisData* GrantFreeResourceExtractionEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    FreeResourceExtractionData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount || resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6879, 0x33, 0) FreeResourceExtractionData;
    data->m_amount = amount;
    data->m_resource = ResourceTypes(resource);
    return data;
}

} // namespace GameCore::AI
