#include "GameEffects/Requirements/PlayerAtWarWithEmergencyPlayer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b7940
const char * PlayerAtWarWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_AT_WAR_WITH_EMERGENCY_MEMBER"; }

// Linux XP2 RVA 0x23b7950
void PlayerAtWarWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
