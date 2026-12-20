#include "GameEffects/Effects/AdjustAccumulatingBonus.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1510
const char * AdjustAccumulatingBonus::GetTypeName() { return "EFFECT_ADJUST_ACCUMULATING_BONUS"; }

// Linux XP2 RVA 0x23a1520
void AdjustAccumulatingBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
