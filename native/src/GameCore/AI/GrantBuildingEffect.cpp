#include "GameCore/AI/GrantBuildingEffect.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20d4840
GameCore::AI::GameEffectAnalysis::AnalysisData * GrantBuildingEffect::InitializeData(const GameEffects::ArgumentList & arguments) const {
    const GameEffects::ArgumentProcessor processor(arguments, {});
    const auto building = processor.GetDefinitionIndex("BuildingType", Definitions::GetBuildingDefinitions(), UINT32_MAX);
    if (building == UINT32_MAX) return nullptr;
    auto data = std::make_unique<GrantBuildingData>();
    data->m_building = BuildingTypes(int(building));
    return data.release();
}

} // namespace GameCore::AI
