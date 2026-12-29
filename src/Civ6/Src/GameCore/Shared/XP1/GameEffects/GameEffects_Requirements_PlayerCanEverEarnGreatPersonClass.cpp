#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerCanEverEarnGreatPersonClass.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerCanEverEarnGreatPersonClass>> autoregPlayerCanEverEarnGreatPersonClass;
}
