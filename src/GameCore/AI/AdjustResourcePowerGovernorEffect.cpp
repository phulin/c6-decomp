#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustResourcePowerGovernorEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustResourcePowerGovernorEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20cb990
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustResourcePowerGovernorEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ResourcePowerGovernorData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4303, 0x33, 0) ResourcePowerGovernorData;
        data->m_amount = amount;
    }
    return data;
}

// Linux XP2 RVA 0x20cba80
bool AdjustResourcePowerGovernorEffect::Analyze(
    GameModifierAnalysis & analysis,
    const GameEffectAnalysis::AnalysisData * baseData,
    AiMapChanges &) const {
    const auto * const data = static_cast<const ResourcePowerGovernorData *>(baseData);
    if (!data || !analysis.Player) return false;
    if (analysis.City) {
        const City::Resources & cityResources = analysis.City->GetResources();
        for (auto * const pkResourceConsumptionInfo :
             Definitions::GetResource_ConsumptionDefinitions()) {
            if (pkResourceConsumptionInfo == nullptr) continue;
            if (pkResourceConsumptionInfo->GetPowerProvided() <= 0) continue;
            const auto * const pkResourceInfo = Definitions::GetResourceDefinitions().Find(
                pkResourceConsumptionInfo->GetResourceTypeHash());
            if (pkResourceInfo == nullptr) continue;
            if (cityResources.CountLocalResourceTypes(
                    static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()), true) <= 0)
                continue;

            const int iBonus = cityResources.CountLocalResourceTypes(
                static_cast<ResourceTypes>(pkResourceInfo->GetCollectionIndex()), true) *
                data->m_amount;
            analysis.ExpectedBonusValue += ValueManager::PowerValue(
                *analysis.Player, *analysis.City, iBonus, FixedPoint{analysis.DiscountRate},
                analysis.StartTurn, analysis.TimeHorizon).AsInt();
        }
        return true;
    }
    return true;
}

} // namespace GameCore::AI
