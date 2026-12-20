#include "GameEffects/Effects/AdjustCityCombatBonus.hpp"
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

// Linux XP2 RVA 0x23a2c70
const char * AdjustCityCombatBonus::GetTypeName() { return "EFFECT_ADJUST_CITY_COMBAT_BONUS"; }

// Linux XP2 RVA 0x23a2c80
void AdjustCityCombatBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
