#include "GameEffects/Effects/AdjustUnitEnemyTerritoryStartMovement.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d7d70
const char * AdjustUnitEnemyTerritoryStartMovement::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENEMY_TERRITORY_START_MOVEMENT"; }

// Linux XP2 RVA 0x23d7d80
void AdjustUnitEnemyTerritoryStartMovement::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
