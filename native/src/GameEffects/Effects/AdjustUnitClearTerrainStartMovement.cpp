#include "GameEffects/Effects/AdjustUnitClearTerrainStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2355be0
const char * AdjustUnitClearTerrainStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_CLEAR_TERRAIN_START_MOVEMENT"; }

// Linux XP2 RVA 0x2355bf0
void AdjustUnitClearTerrainStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
