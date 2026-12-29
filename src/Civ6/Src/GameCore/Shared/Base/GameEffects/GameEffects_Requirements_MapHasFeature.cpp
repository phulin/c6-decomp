#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_MapHasFeature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::MapHasFeature>> autoregMapHasFeature;
}
