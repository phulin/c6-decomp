#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryCombat.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23579f0
const char * AdjustUnitFriendlyTerritoryCombat::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_COMBAT"; }

// Linux XP2 RVA 0x2357a00
void AdjustUnitFriendlyTerritoryCombat::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
