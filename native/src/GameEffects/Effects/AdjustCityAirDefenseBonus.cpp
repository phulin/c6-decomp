#include "GameEffects/Effects/AdjustCityAirDefenseBonus.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a24c0
const char * AdjustCityAirDefenseBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_AIR_DEFENSE_BONUS"; }

// Linux XP2 RVA 0x23a24d0
void AdjustCityAirDefenseBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
