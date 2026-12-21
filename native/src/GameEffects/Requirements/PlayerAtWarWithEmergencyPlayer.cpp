#include "GameEffects/Requirements/PlayerAtWarWithEmergencyPlayer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Memory/Allocator.inl"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7940
const char * PlayerAtWarWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_EMERGENCY_MEMBER"; }

// Linux XP2 RVA 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7960
bool PlayerAtWarWithEmergencyPlayer::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor argumentProcessor(parameters);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2411b50
        [this](GameCore::Player::Instance* const& player) {
            OnPlayerTurnStart(player);
        });
    return true;
}

// Linux XP2 RVA 0x23b78c0
// Linux XP2 RVA 0x23b7920
PlayerAtWarWithEmergencyPlayer::~PlayerAtWarWithEmergencyPlayer() {
    m_OnPlayerTurnStartHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b7b30
void PlayerAtWarWithEmergencyPlayer::OnPlayerTurnStart(const GameEffects::PlayerReference & player) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (subject && subject->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23b7a30
RequirementState PlayerAtWarWithEmergencyPlayer::Test() {
    auto& manager = GameCore::Emergency::Manager::Edit();
    ModifierObjectReferenceList objects;
    const auto* context = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!context || !subject) return RequirementState::NotMet;
    const auto* event = manager.EditEmergency(context->GetEmergency());
    const auto* player = subject->GetPlayer();
    if (!event || !player) return RequirementState::NotMet;
    for (auto it = event->GetMemberPlayers(); it != event->GetMemberPlayersEnd(); ++it) {
        if (player->GetDiplomacy().IsAtWarWith(*it)) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements
