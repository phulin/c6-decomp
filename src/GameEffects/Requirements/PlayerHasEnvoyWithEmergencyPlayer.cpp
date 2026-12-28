#include "GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "au/GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd040
const char * PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ENVOY_WITH_EMERGENCY_DATA_PLAYER"; }

// Linux XP2 RVA 0x23bd050
void PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bcfc0
// Linux XP2 RVA 0x23bd020
PlayerHasEnvoyWithEmergencyPlayer::~PlayerHasEnvoyWithEmergencyPlayer() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bd220
void PlayerHasEnvoyWithEmergencyPlayer::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23bd060
bool PlayerHasEnvoyWithEmergencyPlayer::OnInitialize(const RequirementParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2414080
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23bd110
RequirementState PlayerHasEnvoyWithEmergencyPlayer::Test() {
    auto& emergencies = GameCore::Emergency::Manager::Edit();
    const auto& players = GameCore::Player::Manager::GetInstance();
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto* emergency = emergencies.EditEmergency(context->GetEmergency());
    if (!emergency) return RequirementState::NotMet;
    for (auto it = emergency->GetData(GameCore::Emergency::Instance::CITY_ID);
         it != emergency->GetDataEnd(); ++it) {
        const auto* city = GameCore::City::CManager::GetCityAt(*it);
        if (!city) continue;
        const auto* owner = players.GetValidPlayer(city->GetOriginalOwner());
        if (owner->IsMinor() && owner->GetInfluence().GetMaxTokensReceived(subject->GetPlayerId()) != 0)
            return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer>> autoregPlayerHasEnvoyWithEmergencyPlayer;
}
