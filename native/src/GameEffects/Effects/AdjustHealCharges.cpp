#include "GameEffects/Effects/AdjustHealCharges.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234d540
const char * AdjustHealCharges::GetTypeName() { return "EFFECT_ADJUST_HEAL_CHARGES"; }

// Linux XP2 RVA 0x234d550
void AdjustHealCharges::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
