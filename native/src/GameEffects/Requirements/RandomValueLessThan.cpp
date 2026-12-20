#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2390e80
const char * RandomValueLessThan::GetTypeName() { return "REQUIREMENT_RANDOM_VALUE_LESS_THAN_OR_EQUAL_TO"; }

// Linux XP2 RVA 0x2390e90
void RandomValueLessThan::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
