#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2386400
const char * PlayerIsMajor::GetTypeName() { return "REQUIREMENT_PLAYER_IS_MAJOR"; }

// Linux XP2 RVA 0x2386410
void PlayerIsMajor::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
