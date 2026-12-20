#include "GameEffects/Effects/AdjustUnitMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2359990
const char * AdjustUnitMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_MOVEMENT"; }

// Linux XP2 RVA 0x23599a0
void AdjustUnitMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
