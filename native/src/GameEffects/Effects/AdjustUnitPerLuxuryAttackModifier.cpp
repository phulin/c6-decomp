#include "GameEffects/Effects/AdjustUnitPerLuxuryAttackModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359f70
const char * AdjustUnitPerLuxuryAttackModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PER_LUXURY_ATTACK_MODIFIER"; }

// Linux XP2 RVA 0x2359f80
void AdjustUnitPerLuxuryAttackModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
