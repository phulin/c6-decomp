#include "GameEffects/Effects/AdjustUnitDiploVizCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a9200
const char * AdjustUnitDiploVizCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_DIPLO_VISIBILITY_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a9210
void AdjustUnitDiploVizCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
