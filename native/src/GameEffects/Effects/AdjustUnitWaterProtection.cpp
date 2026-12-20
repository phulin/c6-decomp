#include "GameEffects/Effects/AdjustUnitWaterProtection.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c130
const char * AdjustUnitWaterProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WATER_DAMAGE_PROTECTION"; }

} // namespace GameEffects::Effects
