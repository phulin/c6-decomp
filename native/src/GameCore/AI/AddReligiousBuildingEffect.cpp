#include "GameCore/AI/AddReligiousBuildingEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bd670
GameCore::AI::GameEffectAnalysis::AnalysisData * AddReligiousBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto type = processor.GetDefinitionIndex(
        "BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (type == UINT32_MAX) return nullptr;
    auto data = std::make_unique<BuildingData>();
    data->m_religiousBuilding = BuildingTypes(int(type));
    return data.release();
}

} // namespace GameCore::AI
