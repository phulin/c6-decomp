#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerYieldPerTributaryModEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20da000
GameEffectAnalysis::AnalysisData* AdjustPlayerYieldPerTributaryModEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    YieldChangeData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8277, 0x33, 0) YieldChangeData;
    data->m_multiplier = float(amount) * 0.01f;
    data->m_yield = static_cast<YieldTypes>(yield);
    return data;
}

} // namespace GameCore::AI
