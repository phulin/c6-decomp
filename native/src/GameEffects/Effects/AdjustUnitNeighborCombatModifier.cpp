#include "GameEffects/Effects/AdjustUnitNeighborCombatModifier.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359b50
const char * AdjustUnitNeighborCombatModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_NEIGHBOR_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x2359b60
void AdjustUnitNeighborCombatModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
