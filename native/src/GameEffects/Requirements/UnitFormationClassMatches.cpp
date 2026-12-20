#include "GameEffects/Requirements/UnitFormationClassMatches.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396b20
const char * UnitFormationClassMatches::GetTypeName() { return "REQUIREMENT_UNIT_FORMATION_CLASS_MATCHES"; }

// Linux XP2 RVA 0x2396b30
void UnitFormationClassMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
