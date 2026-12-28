#include "Platform/Memory.hpp"
#include "GameCore/AI/AddReligiousBuildingEffect.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "au/GameCore/AI/AddReligiousBuildingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd670
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    BuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (type != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            5546, 0x33, 0) BuildingData;
        data->m_religiousBuilding = BuildingTypes(int(type));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20bd740
bool AddReligiousBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges& changes) const {
    if (!baseData || !analysis.Player) return false;

    const auto* data = static_cast<const BuildingData*>(baseData);
    if (data->m_religiousBuilding != BuildingTypes(UINT32_MAX)) {
        FixedPoint buildingValue(0);
        const GameCore::PlotCoord invalidPlot;
        for (const GameCore::City::Instance& city : analysis.Player->GetCities()) {
            const FixedPoint value = ValueManager::Value(
                data->m_religiousBuilding, FixedPoint(analysis.DiscountRate), analysis.StartTurn,
                analysis.TimeHorizon, *analysis.Player, city, invalidPlot, changes);
            buildingValue = buildingValue < value ? value : buildingValue;
        }
        analysis.ExpectedBonusValue += buildingValue.AsInt();
        return true;
    }
    return true;
}

} // namespace GameCore::AI
