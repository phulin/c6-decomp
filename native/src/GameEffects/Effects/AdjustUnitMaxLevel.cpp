#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359600
const char * AdjustUnitMaxLevel::GetTypeName() { return "EFFECT_ADJUST_CITY_UNIT_MAX_LEVEL"; }

// Linux XP2 RVA 0x2359610
void AdjustUnitMaxLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
