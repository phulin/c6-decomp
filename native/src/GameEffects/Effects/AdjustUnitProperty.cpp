#include "GameEffects/Effects/AdjustUnitProperty.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a930
const char * AdjustUnitProperty::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROPERTY"; }

// Linux XP2 RVA 0x235a940
void AdjustUnitProperty::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
