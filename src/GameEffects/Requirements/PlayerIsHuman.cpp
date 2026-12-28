#include "GameEffects/Requirements/PlayerIsHuman.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Game/Eras.hpp"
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
#include "au/GameEffects/Requirements/PlayerIsHuman.cpp.h"

// Linux XP2 RVA 0x2386140
bool GameEffects::Requirements::PlayerIsHuman::IsEphemeral() const {
    return true;
}
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386120
const char * PlayerIsHuman::GetTypeName() { return "REQUIREMENT_PLAYER_IS_HUMAN"; }

// Linux XP2 RVA 0x2386130
void PlayerIsHuman::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2386280
// Linux XP2 RVA 0x2386300
PlayerIsHuman::~PlayerIsHuman() {
    m_OnPlayerConnectedHandle.Unsubscribe();
    m_OnPlayerDisconnectedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2386150
bool PlayerIsHuman::OnInitialize(const RequirementParameters& parameters) {
    auto& onPlayerDisconnected = parameters.GameEffects.GetSignals().OnPlayerDisconnected;
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerConnectedHandle = signals.OnPlayerConnected.Subscribe(
        // Linux XP2 RVA 0x2404260
        [this](const GameCore::PlayerTypes& a) {
            OnPlayerConnect(a);
        });
    m_OnPlayerDisconnectedHandle = onPlayerDisconnected.Subscribe(
        // Linux XP2 RVA 0x2404340
        [this](const GameCore::PlayerTypes& a) {
            OnPlayerDisconnect(a);
        });
    return true;
}

// Linux XP2 RVA 0x2386320
RequirementState PlayerIsHuman::Test() {
    RequirementState state = RequirementState::NotMet;
    auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (player && player->IsHuman()) state = RequirementState::Met;
    }
    return state;
}

// Linux XP2 RVA 0x2386360
void PlayerIsHuman::OnPlayerConnect(const GameCore::PlayerTypes& a) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayerId() == a) Invalidate();
}

// Linux XP2 RVA 0x23863b0
void PlayerIsHuman::OnPlayerDisconnect(const GameCore::PlayerTypes& a) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view && view->GetPlayerId() == a) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsHuman.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsHuman>> autoregPlayerIsHuman;
}
