#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23771c0
const char * CityIsOriginalCapital::GetTypeName() { return "REQUIREMENT_CITY_IS_ORIGINAL_CAPITAL"; }

// Linux XP2 RVA 0x23771d0
void CityIsOriginalCapital::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
