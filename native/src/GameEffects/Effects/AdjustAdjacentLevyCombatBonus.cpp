#include "GameEffects/Effects/AdjustAdjacentLevyCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cd050
const char * AdjustAdjacentLevyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_ADJACENT_LEVIED_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23cd060
void AdjustAdjacentLevyCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
