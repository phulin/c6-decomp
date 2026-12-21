#include "GameEffects/Requirements/MapHasFeature.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/ArgumentProcessor.inl"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237ad20
const char * MapHasFeature::GetTypeName() { return "REQUIREMENT_MAP_HAS_FEATURE"; }

// Linux XP2 RVA 0x237ad30
void MapHasFeature::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237ad40
bool MapHasFeature::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    const auto feature = static_cast<GameCore::FeatureTypes>(arguments.GetDefinitionIndex(
        "FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    auto state = GameEffects::RequirementState::NeverMet;
    const auto * view = GetSubject()->QueryInterface<GameEffects::IGameInterface>();
    if (feature != GameCore::FeatureTypes::NO_FEATURE && view) {
        const auto * game = view->GetGame();
        const int plotCount = game->GetMap().GetPlotCount();
        for (int index = 0; index < plotCount; ++index) {
            const auto * plot = game->GetMap().GetPlot(index);
            if (plot && plot->GetFeatureType() == feature) {
                state = GameEffects::RequirementState::AlwaysMet;
                break;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements
