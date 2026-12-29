#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
namespace GameCore::AI {
inline bool AdjustDistrictGreatPersonEffect::AnalyzeDefault(GameCore::AI::GameModifierAnalysis & analysis, const GameCore::AI::GameEffectAnalysis::AnalysisData * baseData) const {
    const auto* data = static_cast<const DistrictGppData*>(baseData);
    if (!data) return false;
    const auto value = ValueManager::DiscountTimedIncomeStream(
        ValueManager::NormalizePseudoYields(FixedPoint{float(data->m_amount) * 0.5f},
            data->m_gppYieldType, analysis.Player, static_cast<PlayerTypes>(-1)),
        FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}
}

#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustGreatPersonPatronageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6349, 0x33, 0) PatronageData;
    data->yieldType = YieldTypes(int(processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX)));
    data->m_amount = amount;
    return data;
}
}
namespace GameCore::AI {
inline bool AdjustGreatPersonPatronageEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    if (!baseData) return false;

    const PatronageData* const data = static_cast<const PatronageData*>(baseData);
    YieldTypes yieldType = data->yieldType;
    if (yieldType == static_cast<YieldTypes>(-1)) yieldType = analysis.Yield;
    if (yieldType == static_cast<YieldTypes>(-1)) return false;

    const Definition::DefinitionCollectionWithTypeIndex<Definition::GreatPersonClass>& greatPeople =
        Definitions::GetGreatPersonClassDefinitions();
    const Game::GreatPeople& timeline = Game::GreatPeople::Get();
    FixedPoint bestCostPerson{-1};
    for (Definition::GreatPersonClass* const& greatPersonClass : greatPeople) {
        const GreatPersonClassTypes gpClass =
            static_cast<GreatPersonClassTypes>(greatPersonClass->GetCollectionIndex());
        const GreatPersonIndividualTypes gpIndividual = timeline.GetAvailablePersonByClass(gpClass);
        if (gpIndividual == static_cast<GreatPersonIndividualTypes>(-1)) continue;

        const FixedPoint patronCost{timeline.GetPatronizeCost(
            analysis.Player->GetID(), gpIndividual, yieldType)};
        bestCostPerson = bestCostPerson < patronCost ? patronCost : bestCostPerson;
    }

    const FixedPoint bonus = bestCostPerson.ScaleByPercentage(
        FixedPoint{data->m_amount}, nullptr);
    analysis.ExpectedBonusValue += ValueManager::DiscountFixedAmount(
        bonus * FixedPoint{0.5f}, FixedPoint{analysis.DiscountRate}, analysis.StartTurn).AsInt();
    return true;
}
}

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerValidBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    ValidBuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6616, 0x33, 0) ValidBuildingData;
    data->m_building = BuildingTypes(int(building));
    return data;
}
}
namespace GameCore::AI {
inline bool AdjustPlayerValidBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    const auto* data = static_cast<const ValidBuildingData*>(baseData);
    if (!data) return false;

    FixedPointT<8> maxBuildingValue{0};
    if (analysis.Player) {
        const auto& cities = analysis.Player->GetCities();
        auto city = cities.begin();
        const auto end = cities.end();
        while (city != end) {
            const auto& currentCity = *city;
            const FixedPointT<8> value = ValueManager::Value(
                data->m_building, FixedPointT<8>{analysis.DiscountRate}, analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, currentCity, currentCity.GetLocation(), changes);
            maxBuildingValue = maxBuildingValue < value ? value : maxBuildingValue;
            ++city;
        }
    }

    analysis.ExpectedBonusValue += int(float(maxBuildingValue.AsInt()) * 1.5f);
    return true;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerYieldPerGreatPersonEffect::InitializeData(
    const GameEffects::ArgumentList & arguments) const {
    YieldChangeData * data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    const auto yield = processor.GetDefinitionIndex(
        "YieldType", Definitions::GetYieldDefinitions(), UINT32_MAX);
    if (!amount || yield == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        7635, 0x33, 0) YieldChangeData;
    data->m_amount = amount;
    data->m_yield = static_cast<YieldTypes>(yield);
    data->m_resource = static_cast<ResourceTypes>(processor.GetDefinitionIndex(
        "ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX));
    data->m_gpType = static_cast<GreatPersonClassTypes>(processor.GetDefinitionIndex(
        "GreatPersonClassType", Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));
    return data;
}
}
namespace GameCore::AI {
inline bool AdjustPlayerYieldPerGreatPersonEffect::Analyze(
    GameModifierAnalysis & analysis, const AnalysisData * baseData, AiMapChanges &) const {
    const auto * data = static_cast<const YieldChangeData *>(baseData);
    if (!data) return false;
    if (!analysis.Player) return true;
    if (analysis.Yield != static_cast<YieldTypes>(-1) && analysis.Yield != data->m_yield) return true;
    const int count = analysis.Player->GetResources().GetResourceAmount(
        data->m_resource, ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true);
    const int amount = int(unsigned(count) * unsigned(data->m_amount));
    const auto stream = ValueManager::NormalizeYields(FixedPoint{amount}, data->m_yield, nullptr);
    const auto value =
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.TimeHorizon) -
        ValueManager::DiscountIncomeStream(stream, FixedPoint{analysis.DiscountRate}, analysis.StartTurn);
    analysis.ExpectedBonusValue += unsigned(value.AsInt());
    return true;
}
}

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

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* AdjustUnitLoyaltyDamageEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    DamageData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (amount) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            4843, 0x33, 0) DamageData;
        data->m_amount = amount;
    }
    return data;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
namespace GameCore::AI {
inline GameEffectAnalysis::AnalysisData* GrantHeroEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    HeroData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto heroType = processor.GetDefinitionIndex(
        "HeroClassType", Definitions::GetHeroClassDefinitions(), UINT32_MAX);
    const auto building = processor.GetDefinitionIndex(
        "LocationBuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (heroType == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        0x16bd, 0x33, 0) HeroData;
    data->m_heroType = HeroClassTypes(int(heroType));
    data->m_building = BuildingTypes(int(building));
    return data;
}
}
namespace GameCore::AI {
inline bool GrantHeroEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    analysis.ExpectedBonusValue += 1000;
    return true;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * GrantFreeResourceVisibilityEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    FreeResourceVisbilityData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto resource = processor.GetDefinitionIndex("ResourceType", Definitions::GetResourceDefinitions(), UINT32_MAX);
    if (resource == UINT32_MAX) return nullptr;
    data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        6919, 0x33, 0) FreeResourceVisbilityData;
    data->m_resource = ResourceTypes(resource);
    return data;
}
}
namespace GameCore::AI {
inline bool GrantFreeResourceVisibilityEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData || !analysis.Player) return false;
    const auto* const data = static_cast<const FreeResourceVisbilityData*>(baseData);
    if (!analysis.Player->GetResources().IsResourceVisible(data->m_resource)) {
        analysis.ExpectedBonusValue += 150;
    }
    return true;
}
}

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
namespace GameCore::AI {
inline GameCore::AI::GameEffectAnalysis::AnalysisData * PlayerTokenForTradeRouteEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const int amount = processor.GetNumericValue("Amount", 0).AsInt();
    if (!amount) return nullptr;
    auto* data = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
        4122, 0x33, 0) PlayerTokenForTradeRouteData;
    data->m_amount = amount;
    return data;
}
}
