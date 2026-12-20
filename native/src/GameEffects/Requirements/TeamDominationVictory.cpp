#include "GameEffects/Requirements/TeamDominationVictory.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23c9040
const char * TeamDominationVictory::GetTypeName() { return "REQUIREMENT_TEAM_DOMINATION_VICTORY"; }

// Linux XP2 RVA 0x23c9050
void TeamDominationVictory::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
