#include "GameEffects/Effects/AdjustUnitStrengthReductionForDamageModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235b770
const char * AdjustUnitStrengthReductionForDamageModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_STRENGTH_REDUCTION_FOR_DAMAGE_MODIFIER"; }

// Linux XP2 RVA 0x235b780
void AdjustUnitStrengthReductionForDamageModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
