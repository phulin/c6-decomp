#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustWmdCountEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/WMD.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d0450
GameEffectAnalysis::AnalysisData* AdjustWmdCountEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    WmdData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto type = processor.GetDefinitionIndex("Type", Definitions::GetWMDDefinitions(), UINT32_MAX);
    if (!amount || type == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        5546, 0x33, 0) WmdData;
    data->m_amount = amount;
    data->m_bombType = WMDTypes(type);
    return data;
}

} // namespace GameCore::AI
