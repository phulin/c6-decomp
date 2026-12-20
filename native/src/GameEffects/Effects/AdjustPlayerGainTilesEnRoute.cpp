#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a75e0
const char * AdjustPlayerGainTilesEnRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_GAIN_TILES_EN_ROUTE"; }

// Linux XP2 RVA 0x23a75f0
void AdjustPlayerGainTilesEnRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
