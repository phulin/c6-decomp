#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2389470
const char * PlayerTypeMatches::GetTypeName() { return "REQUIREMENT_PLAYER_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389480
void PlayerTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
