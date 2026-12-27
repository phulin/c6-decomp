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
#include "au/GameEffects/Requirements/PlayerAtWarWithEmergencyPlayer.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7940
const char * PlayerAtWarWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_EMERGENCY_MEMBER"; }

// Linux XP2 RVA 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b7960
bool PlayerAtWarWithEmergencyPlayer::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor args(parameters);
    // Linux XP2 RVA 0x2411b50
    auto listener = [this](const PlayerReference& player) {
        OnPlayerTurnStart(player);
    };
    auto& gameEvents = parameters.GameEffects.GetSignals();
    m_OnPlayerTurnStartHandle = gameEvents.OnPlayerTurnStarted.Subscribe(listener);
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
    auto& emergencyManager = GameCore::Emergency::Manager::Edit();
    RequirementState state = RequirementState::NotMet;
    ModifierObjectReferenceList list;
    const auto* emergencyInterface = GetContext()->QueryInterface<IEmergencyInterface>();
    const auto* opponentPlayerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
    if (emergencyInterface && opponentPlayerInterface) {
        const auto& emergencyRef = emergencyInterface->GetEmergency();
        auto* pInstance = emergencyManager.EditEmergency(emergencyRef);
        const auto* playerOpponent = opponentPlayerInterface->GetPlayer();
        if (pInstance && playerOpponent) {
            for (const auto* playerID = pInstance->GetMemberPlayers();
                 playerID != pInstance->GetMemberPlayersEnd(); ++playerID) {
                if (playerOpponent->GetDiplomacy().IsAtWarWith(*playerID)) {
                    state = RequirementState::Met;
                    break;
                }
            }
        }
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerAtWarWithEmergencyPlayer.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>> autoregPlayerAtWarWithEmergencyPlayer;
}
