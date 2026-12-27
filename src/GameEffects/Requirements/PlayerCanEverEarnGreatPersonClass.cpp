#include "GameEffects/Requirements/PlayerCanEverEarnGreatPersonClass.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "au/GameEffects/Requirements/PlayerCanEverEarnGreatPersonClass.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b8230
void PlayerCanEverEarnGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b8350
// Linux XP2 RVA 0x23b83b0
PlayerCanEverEarnGreatPersonClass::~PlayerCanEverEarnGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
}

// Linux XP2 RVA 0x23b8220
const char* PlayerCanEverEarnGreatPersonClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_CAN_EVER_EARN_GREAT_PERSON_CLASS";
}

// Linux XP2 RVA 0x23b8240
bool PlayerCanEverEarnGreatPersonClass::OnInitialize(
    const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(arguments.GetDefinitionIndex(
        "GreatPersonClass", GameCore::Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGreatPersonCreated = signals.OnGreatPersonCreated.Subscribe(
        [this](GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes individual,
               GameCore::YieldTypes, int) {
            OnGreatPersonCreated(unit, individual);
        });
    return true;
}

// Linux XP2 RVA 0x23b83d0
RequirementState PlayerCanEverEarnGreatPersonClass::Test() {
    const auto& context = GetContext();
    const auto* player = context->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto* game = context->QueryInterface<IGameInterface>()->GetGame();
    if (player) {
        if (game) {
            if (GameCore::Game::GreatPeople::Get().CanEverEarnClass(
                    player->GetID(), m_GreatPersonClass, true, nullptr)) {
                return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b8460
void PlayerCanEverEarnGreatPersonClass::OnGreatPersonCreated(
    const GameEffects::UnitReference unit, GameCore::GreatPersonIndividualTypes) {
    if (unit && unit->GetGreatPerson().GetClass() == m_GreatPersonClass) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerCanEverEarnGreatPersonClass.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>> autoregPlayerCanEverEarnGreatPersonClass;
}
