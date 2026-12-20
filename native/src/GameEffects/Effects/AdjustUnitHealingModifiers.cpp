#include "GameEffects/Effects/AdjustUnitHealingModifiers.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358160
const char * AdjustUnitHealingModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"; }

// Linux XP2 RVA 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
