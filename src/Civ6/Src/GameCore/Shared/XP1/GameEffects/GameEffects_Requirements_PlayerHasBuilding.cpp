#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/PlayerHasBuilding.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bc590
const char * PlayerHasBuilding::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_BUILDING"; }

// Linux XP2 RVA 0x23bc5a0
void PlayerHasBuilding::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bc5b0
bool PlayerHasBuilding::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eBuilding = GameCore::BuildingTypes(
        args.GetDefinitionIndex("BuildingType", GameCore::Definitions::GetBuildingDefinitions(), -1));
    // Linux XP2 RVA 0x2413cf0
    auto listener = [this](GameCore::City::Instance* city, GameCore::BuildingTypes building, int, bool original) {
        if (city && original) OnBuildingCompleted(city, building, original);
    };
    auto& gameEvents = parameters.GameEffects.GetSignals();
    m_OnBuildingConstructedHandle = gameEvents.OnBuildingConstructed.Subscribe(listener);
    return true;
}

// Linux XP2 RVA 0x23bc6c0
// Linux XP2 RVA 0x23bc720
PlayerHasBuilding::~PlayerHasBuilding() {
    m_OnBuildingConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bc7a0
void PlayerHasBuilding::OnBuildingCompleted(
    const GameCore::City::Instance * city,
    GameCore::BuildingTypes,
    bool) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject->GetID() == city->GetOwner()) Invalidate();
}

// Linux XP2 RVA 0x23bc740
RequirementState PlayerHasBuilding::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (m_eBuilding != GameCore::BuildingTypes::NO_BUILDING) {
            if (player->GetCities().GetNumBuildings(m_eBuilding) > 0) {
                return RequirementState::AlwaysMet;
            }
        }
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasBuilding>> autoregPlayerHasBuilding;
}
