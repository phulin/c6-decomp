#include "GameEffects/Effects/AdjustUnitNumAttacks.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359de0
const char * AdjustUnitNumAttacks::GetTypeName() { return "EFFECT_ADJUST_UNIT_NUM_ATTACKS"; }

// Linux XP2 RVA 0x2359df0
void AdjustUnitNumAttacks::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
