#include "Platform/Memory.hpp"
#include "GameCore/AI/AdjustPlayerValidBuildingEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AdjustPlayerValidBuildingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4420
GameCore::AI::GameEffectAnalysis::AnalysisData * AdjustPlayerValidBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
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

// Linux XP2 RVA 0x20d44f0
bool AdjustPlayerValidBuildingEffect::Analyze(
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

} // namespace GameCore::AI

#include "FixedPointT.inl"
