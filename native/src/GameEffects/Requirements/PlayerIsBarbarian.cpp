#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385e90
const char * PlayerIsBarbarian::GetTypeName() { return "REQUIREMENT_PLAYER_IS_BARBARIAN"; }

// Linux XP2 RVA 0x2385ea0
void PlayerIsBarbarian::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
