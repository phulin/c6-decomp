#include "GameCore/Emergency/Instance.inl"
#include "GameEffects/Requirements/PlayerIsEmergencyTarget.hpp"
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
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IEmergencyInterface.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameEffects/ModifierObjectReferenceList.hpp"
#include "GameEffects/Memory/Allocator.inl"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerIsEmergencyTarget.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerIsEmergencyTarget>> autoregPlayerIsEmergencyTarget;
}
