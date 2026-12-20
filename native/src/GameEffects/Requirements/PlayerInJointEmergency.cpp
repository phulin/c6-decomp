#include "GameEffects/Requirements/PlayerInJointEmergency.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Emergency/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3710
const char * PlayerInJointEmergency::GetTypeName() { return "REQUIREMENT_PLAYER_IN_JOINT_EMERGENCY"; }

// Linux XP2 RVA 0x23f3720
void PlayerInJointEmergency::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23f38a0
// Linux XP2 RVA 0x23f3920
PlayerInJointEmergency::~PlayerInJointEmergency() {
    m_OnEmergencyStartHandle.Unsubscribe();
    m_OnEmergencyEndHandle.Unsubscribe();
}

} // namespace GameEffects::Requirements
