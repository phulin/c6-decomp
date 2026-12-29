#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerIsEmergencyTarget.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "au/GameEffects/Requirements/PlayerIsEmergencyTarget.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bf630
const char * PlayerIsEmergencyTarget::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_TARGET"; }

// Linux XP2 RVA 0x23bf640
void PlayerIsEmergencyTarget::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bf650
bool PlayerIsEmergencyTarget::OnInitialize(const RequirementParameters&) {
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
                state = playerID == pInstance->GetTarget()
                    ? GameEffects::RequirementState::AlwaysMet
                    : GameEffects::RequirementState::NeverMet;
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
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyTarget>> autoregPlayerIsEmergencyTarget;
}
