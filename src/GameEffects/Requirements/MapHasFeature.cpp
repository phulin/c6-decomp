#include "GameEffects/Requirements/MapHasFeature.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Requirements/MapHasFeature.cpp.h"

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
    auto * view = GetSubject()->QueryInterface<GameEffects::IGameInterface>();
    auto state = GameEffects::RequirementState::NeverMet;
    if (view && feature != GameCore::FeatureTypes::NO_FEATURE) {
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/MapHasFeature.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::MapHasFeature>> autoregMapHasFeature;
}
