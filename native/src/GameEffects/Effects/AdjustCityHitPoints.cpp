#include "GameEffects/Effects/AdjustCityHitPoints.hpp"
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

// Linux XP2 RVA 0x23437e0
const char * AdjustCityHitPoints::GetTypeName() { return "EFFECT_ADJUST_CITY_HIT_POINTS"; }

// Linux XP2 RVA 0x23437f0
void AdjustCityHitPoints::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
