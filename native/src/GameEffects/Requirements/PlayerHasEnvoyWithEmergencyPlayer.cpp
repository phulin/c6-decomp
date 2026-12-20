#include "GameEffects/Requirements/PlayerHasEnvoyWithEmergencyPlayer.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd040
const char * PlayerHasEnvoyWithEmergencyPlayer::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_ENVOY_WITH_EMERGENCY_DATA_PLAYER"; }

// Linux XP2 RVA 0x23bd050
void PlayerHasEnvoyWithEmergencyPlayer::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
