#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235cfa0
const char * AssignCityProperty::GetTypeName() { return "EFFECT_ASSIGN_CITY_PROPERTY"; }

// Linux XP2 RVA 0x235cfb0
void AssignCityProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
