#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Consumption.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustRiverDistrictEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbc10
GameEffectAnalysis::AnalysisData* AdjustRiverDistrictEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4642, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cbd50
bool AdjustRiverDistrictEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const AdjustCostData*>(baseData);
    if (!data) return false;
    if (!analysis.City || !analysis.Player) return true;

    const auto& cityAi = analysis.City->GetCityBuildAI();
    const auto& districtDefs = Definitions::GetDistrictDefinitions();
    FixedPoint bestValue{0};
    for (const auto& district : districtDefs) {
        const DistrictTypes districtType = static_cast<DistrictTypes>(district->GetCollectionIndex());
        const auto* plot = cityAi.GetBestLocationFor(districtType, false);
        if (!plot || !plot->IsRiver()) continue;
        const int curCost = analysis.Player->GetDistricts().GetCost(districtType);
        if (data->m_amount * FixedPoint{curCost} > bestValue)
            bestValue = data->m_amount * FixedPoint{curCost};
    }
    const auto value = ValueManager::DiscountFixedAmount(
        ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += value.AsInt();
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustRiverWonderEffect.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_PRODUCTION;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x20cbf20
GameEffectAnalysis::AnalysisData* AdjustRiverWonderEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    AdjustCostData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4399, 0x33, 0) AdjustCostData;
        data->m_amount = float(amount) * 0.01f;
    }
    return data;
}

// Linux XP2 RVA 0x20cc060
bool AdjustRiverWonderEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;
    const auto* data = static_cast<const AdjustCostData*>(baseData);

    if (analysis.City && analysis.Player) {
        const auto& cityAi = analysis.City->GetCityBuildAI();
        const auto& buildingDefs = Definitions::GetBuildingDefinitions();
        FixedPoint bestValue = 0;
        for (const auto& building : buildingDefs) {
            const auto buildingType = BuildingTypes(building->GetCollectionIndex());
            const auto* plot = cityAi.GetBestLocationFor(buildingType, nullptr, nullptr);
            if (building->IsRequiresPlacement() && plot && plot->IsRiver()) {
                const int curCost = building->GetCost();
                if (data->m_amount * curCost > bestValue) {
                    bestValue = data->m_amount * curCost;
                }
            }
        }

        analysis.ExpectedBonusValue += unsigned(ValueManager::DiscountFixedAmount(
            ValueManager::NormalizeYields(bestValue, YIELD_PRODUCTION, nullptr),
            analysis.DiscountRate, analysis.StartTurn).AsInt());
    }
    return true;
}

} // namespace GameCore::AI
