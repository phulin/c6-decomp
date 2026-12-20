#include "GameEffects/Effects/AdjustUnitPerUnusedMovementCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d8300
const char * AdjustUnitPerUnusedMovementCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_UNUSED_MOVEMENT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d8310
void AdjustUnitPerUnusedMovementCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
