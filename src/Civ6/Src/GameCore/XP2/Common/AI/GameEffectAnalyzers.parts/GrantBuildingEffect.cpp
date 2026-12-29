#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "au/GameCore/AI/GrantBuildingEffect.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4840
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    GrantBuildingData* data = nullptr;
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building != UINT32_MAX) {
        data = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GameEffectAnalyzers.cpp",
            6694, 0x33, 0) GrantBuildingData;
        data->m_building = BuildingTypes(int(building));
        return data;
    }
    return nullptr;
}

// Linux XP2 RVA 0x20d4910
bool GrantBuildingEffect::Analyze(
    GameModifierAnalysis& analysis, const GameEffectAnalysis::AnalysisData* baseData,
    AiMapChanges&) const {
    if (!baseData) return false;
    const auto* const data = static_cast<const GrantBuildingData*>(baseData);
    if (!analysis.City) return true;
    if (analysis.City->GetBuildings().HasBuilding(data->m_building)) return true;

    const auto& buildQueue = analysis.City->GetBuildQueue();
    if (buildQueue.CanConstruct(data->m_building, false, PlotCoord{}, nullptr, false, false,
                                false, false, false)) {
        analysis.ExpectedBonusValue += Definitions::GetBuildingDefinitions()
                                           .At(static_cast<unsigned int>(data->m_building))->GetCost();
    }
    return true;
}

} // namespace GameCore::AI
