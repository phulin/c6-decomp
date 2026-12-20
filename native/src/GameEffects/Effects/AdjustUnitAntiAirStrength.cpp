#include "GameEffects/Effects/AdjustUnitAntiAirStrength.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d77b0
const char * AdjustUnitAntiAirStrength::GetTypeName() { return "EFFECT_ADJUST_UNIT_ANTI_AIR_STRENGTH"; }

// Linux XP2 RVA 0x23d77c0
void AdjustUnitAntiAirStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
