#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustResourceAccumulationEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustResourceAccumulationEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d6c60
GameEffectAnalysis::AnalysisData* AdjustResourceAccumulationEffect::InitializeData(const GameEffects::ArgumentList& arguments) const {
    PlayerResourceAccumulationtData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (!amount) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7394, 0x33, 0) PlayerResourceAccumulationtData;
    data->m_amount = amount;
    data->eResource = ResourceTypes(resource);
    return data;
}

// Linux XP2 RVA 0x20d6d90
bool AdjustResourceAccumulationEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const PlayerResourceAccumulationtData*>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;

    const auto& playerResources = analysis.Player->GetResources();
    if (data->eResource != static_cast<ResourceTypes>(-1)) {
        const int iBonus = playerResources.GetResourceAmount(
            data->eResource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) * data->m_amount;
        const auto value = ValueManager::GainResourceValue(
            *analysis.Player, data->eResource, iBonus, FixedPoint(analysis.DiscountRate),
            analysis.StartTurn, analysis.TimeHorizon);
        analysis.ExpectedBonusValue += value.AsInt();
    } else {
        for (auto* const pkResourceInfo : Definitions::GetResourceDefinitions()) {
            if (!pkResourceInfo) continue;

            const auto* pkResourceConsumptionInfo =
                Definitions::GetResource_ConsumptionDefinitions().Find(pkResourceInfo->GetTypeHash());
            if (!pkResourceConsumptionInfo || !pkResourceConsumptionInfo->IsAccumulate()) continue;

            const int iBonus = playerResources.GetResourceAmount(
                static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()),
                ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) * data->m_amount;
            const auto value = ValueManager::GainResourceValue(
                *analysis.Player, static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()),
                iBonus, FixedPoint(analysis.DiscountRate), analysis.StartTurn, analysis.TimeHorizon);
            analysis.ExpectedBonusValue += value.AsInt();
        }
    }
    return true;
}

} // namespace GameCore::AI
