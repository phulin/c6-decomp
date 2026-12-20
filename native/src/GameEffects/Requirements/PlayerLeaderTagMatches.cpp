#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23870d0
const char * PlayerLeaderTagMatches::GetTypeName() { return "REQUIREMENT_PLAYER_LEADER_TAG_MATCHES"; }

} // namespace GameEffects::Requirements
