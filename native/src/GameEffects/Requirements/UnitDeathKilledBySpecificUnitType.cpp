#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23962c0
const char * UnitDeathKilledBySpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_KILLED_BY_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x23962d0
void UnitDeathKilledBySpecificUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
