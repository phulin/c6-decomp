#include "GameEffects/Effects/AddUpgradeMilitaryFormationOnCityConquest.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a14a0
const char * AddUpgradeMilitaryFormationOnCityConquest::GetTypeName() { return "EFFECT_ADD_PLAYER_UPGRADE_MILITARY_FORMATION_ON_CITY_CONQUEST"; }

// Linux XP2 RVA 0x23a14b0
void AddUpgradeMilitaryFormationOnCityConquest::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
