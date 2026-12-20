#include "GameEffects/Effects/AdjustBonusRate.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1ee0
const char * AdjustBonusRate::GetTypeName() { return "EFFECT_ADJUST_BONUS_RATE"; }

// Linux XP2 RVA 0x23a1ef0
void AdjustBonusRate::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
