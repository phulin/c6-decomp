#include "GameEffects/Requirements/TeamDiplomaticVictory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f3e40
const char * TeamDiplomaticVictory::GetTypeName() { return "REQUIREMENT_TEAM_DIPLOMATIC_VICTORY"; }

} // namespace GameEffects::Requirements
