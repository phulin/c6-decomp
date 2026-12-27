#include "GameEffects/Requirements/PlayerHasBuilding.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasBuilding.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasBuilding>> autoregPlayerHasBuilding;
}
