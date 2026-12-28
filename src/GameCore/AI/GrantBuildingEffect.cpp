#include "Platform/Memory.hpp"
#include "GameCore/AI/GrantBuildingEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/BuildQueue.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/ArgumentProcessor.inl"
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
