#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2396fb0
const char * UnitHasPromotion::GetTypeName() { return "REQUIREMENT_UNIT_HAS_PROMOTION"; }

// Linux XP2 RVA 0x2396fc0
void UnitHasPromotion::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
