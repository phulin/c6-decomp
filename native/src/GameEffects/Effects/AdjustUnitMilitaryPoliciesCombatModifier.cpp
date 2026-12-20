#include "GameEffects/Effects/AdjustUnitMilitaryPoliciesCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23597f0
const char * AdjustUnitMilitaryPoliciesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_POLICIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359800
void AdjustUnitMilitaryPoliciesCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
