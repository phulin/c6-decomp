#include "GameEffects/Effects/AdjustPlayerImprovedRouteLevel.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234ebd0
const char * AdjustPlayerImprovedRouteLevel::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMPROVED_ROUTE_LEVEL"; }

// Linux XP2 RVA 0x234ebe0
void AdjustPlayerImprovedRouteLevel::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
