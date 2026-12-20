#include "GameEffects/Effects/AdjustUnitAgainstDistrictCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d76d0
const char * AdjustUnitAgainstDistrictCombatBonus::GetTypeName() { return "EFFECT_ADJUST_UNIT_AGAINST_DISTRICT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d76e0
void AdjustUnitAgainstDistrictCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
