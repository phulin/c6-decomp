#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
