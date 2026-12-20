#include "GameEffects/Effects/AdjustUnitHolyCitiesCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358770
const char * AdjustUnitHolyCitiesCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_HOLY_CITIES_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2358780
void AdjustUnitHolyCitiesCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
