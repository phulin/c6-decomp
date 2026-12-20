#include "GameEffects/Effects/AdjustUnitWMDProtection.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235bf30
const char * AdjustUnitWMDProtection::GetTypeName() { return "EFFECT_ADJUST_UNIT_WMD_PROTECTION"; }

} // namespace GameEffects::Effects
