#include "GameEffects/Effects/AdjustCityInnerDefense.hpp"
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

// Linux XP2 RVA 0x2347170
const char * AdjustCityInnerDefense::GetTypeName() { return "EFFECT_ADJUST_CITY_INNER_DEFENSE"; }

// Linux XP2 RVA 0x2347180
void AdjustCityInnerDefense::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
