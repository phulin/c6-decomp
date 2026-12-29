#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerAtWarWithEmergencyMember.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer>> autoregPlayerAtWarWithEmergencyPlayer;
}
