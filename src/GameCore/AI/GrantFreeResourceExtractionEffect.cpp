#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantFreeResourceExtractionEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantFreeResourceExtractionEffect.cpp.h"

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
        7713, 0x33, 0) FreeResourceExtractionData;
    data->m_amount = amount;
    data->m_resource = ResourceTypes(resource);
    return data;
}

// Linux XP2 RVA 0x20d52f0
bool GrantFreeResourceExtractionEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.City || !analysis.Player) return false;
    const auto* const data = static_cast<const FreeResourceExtractionData*>(baseData);
    const City::Resources& cityResources = analysis.City->GetResources();
    if (cityResources.CountLocalResourceTypes(data->m_resource, true) > 0) {
        const int iBonus = cityResources.CountLocalResourceTypes(data->m_resource, true) * data->m_amount;
        analysis.ExpectedBonusValue += ValueManager::GainResourceValue(
            *analysis.Player, data->m_resource, iBonus, FixedPoint{analysis.DiscountRate},
            analysis.StartTurn, analysis.TimeHorizon).AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
