#include "GameEffects/Requirements/PlayerIsEmergencyMemberWithScore.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3b40
const char * PlayerIsEmergencyMemberWithScore::GetTypeName() { return "REQUIREMENT_PLAYER_IS_EMERGENCY_MEMBER_WITH_SCORE"; }

// Linux XP2 RVA 0x23f3b50
void PlayerIsEmergencyMemberWithScore::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
