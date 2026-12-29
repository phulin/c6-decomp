#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Requirements_PlayerIsMemberWithScore.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyMemberWithScore>> autoregPlayerIsEmergencyMemberWithScore;
}
