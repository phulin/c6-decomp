#include "GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "au/GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3b40
const char * PlayerIsEmergencyMemberWithScore::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_MEMBER_WITH_SCORE"; }

// Linux XP2 RVA 0x23f3b50
void PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f3b60
bool PlayerIsEmergencyMemberWithScore::OnInitialize(const RequirementParameters&) {
    GameCore::Emergency::Manager& emergencyManager = GameCore::Emergency::Manager::Edit();
    GameEffects::ModifierObjectReferenceList list;
    GameEffects::IEmergencyInterface* emergencyInterface =
        GetContext()->QueryInterface<GameEffects::IEmergencyInterface>();
    GameEffects::RequirementState state = GameEffects::RequirementState::NeverMet;
    if (emergencyInterface) {
        const auto& emergencyRef = emergencyInterface->GetEmergency();
        GameCore::Emergency::Instance* pInstance = emergencyManager.EditEmergency(emergencyRef);
        if (pInstance) {
            GameEffects::IPlayerInterface* playerInterface =
                GetSubject()->QueryInterface<GameEffects::IPlayerInterface>();
            if (playerInterface) {
                const GameCore::PlayerTypes playerID = playerInterface->GetPlayerId();
                if (pInstance->ContainsPlayerID(playerID) && pInstance->GetPlayerScore(playerID) != 0)
                    state = GameEffects::RequirementState::AlwaysMet;
            }
        }
    }
    SetState(state);
    return true;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>> autoregPlayerIsEmergencyMemberWithScore;
}
