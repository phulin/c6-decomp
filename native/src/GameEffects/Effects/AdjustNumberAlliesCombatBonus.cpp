#include "GameEffects/Effects/AdjustNumberAlliesCombatBonus.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d2360
const char * AdjustNumberAlliesCombatBonus::GetTypeName() { return "EFFECT_ADJUST_NUMBER_ALLIES_UNIT_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23d2370
void AdjustNumberAlliesCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
