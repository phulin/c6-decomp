#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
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
