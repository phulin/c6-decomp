#include "GameEffects/Effects/AdjustUnitPostCombatHeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a130
const char * AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
