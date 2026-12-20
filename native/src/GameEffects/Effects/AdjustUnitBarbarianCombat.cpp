#include "GameEffects/Effects/AdjustUnitBarbarianCombat.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23555b0
const char * AdjustUnitBarbarianCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_BARBARIAN_COMBAT"; }

// Linux XP2 RVA 0x23555c0
void AdjustUnitBarbarianCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
