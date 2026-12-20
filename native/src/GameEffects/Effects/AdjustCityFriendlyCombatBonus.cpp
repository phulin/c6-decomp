#include "GameEffects/Effects/AdjustCityFriendlyCombatBonus.hpp"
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

// Linux XP2 RVA 0x23ced60
const char * AdjustCityFriendlyCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_FRIENDLY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23ced70
void AdjustCityFriendlyCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
