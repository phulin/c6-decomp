#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3490
const char * AdjustCityIgnoreStrategicResourceRequirements::GetTypeName() { return "EFFECT_ADJUST_CITY_IGNORE_STRATEGIC_RESOURCE_REQUIREMENTS"; }

// Linux XP2 RVA 0x23a34a0
void AdjustCityIgnoreStrategicResourceRequirements::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
