#include "GameEffects/Effects/AdjustPlayerTargetCitySpyYieldPercent.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350990
const char * AdjustPlayerTargetCitySpyYieldPercent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TARGET_CITY_SPY_YIELD_PERCENT"; }

// Linux XP2 RVA 0x23509a0
void AdjustPlayerTargetCitySpyYieldPercent::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
