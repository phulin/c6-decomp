#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
#include "GameEffects/Objects/UnitDeath.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396440
const char * UnitDeathSpecificUnitType::GetTypeName() { return "REQUIREMENT_UNITDEATH_SPECIFIC_UNIT_TYPE"; }

// Linux XP2 RVA 0x2396450
void UnitDeathSpecificUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
