#pragma once
#include "GameCore/AI/AdjustCitySpyYieldEffect.hpp"
#include "Platform/Memory.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustCitySpyYieldEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    SpyYieldData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Percent", 0).AsInt();
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        8074, 0x33, 0) SpyYieldData;
    data->m_percentage = float(amount) * 0.01f;
    data->m_yield = YieldTypes(processor.GetDefinitionIndex("YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX));
    return data;
}
}
namespace GameCore::AI {
inline bool AdjustCitySpyYieldEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    if (!analysis.Player) return true;
    const auto& data = *static_cast<const SpyYieldData*>(baseData);
    const auto value = ValueManager::NormalizeYields(data.m_percentage * FixedPoint{100}, data.m_yield, analysis.Player);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}
}
