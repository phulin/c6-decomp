#include "GameEffects/Effects/AdjustUnitFriendlyTerritoryStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357ad0
const char * AdjustUnitFriendlyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_FRIENDLY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x2357ae0
void AdjustUnitFriendlyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
