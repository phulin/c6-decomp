#include "GameEffects/Effects/AdjustPlayerImmediateTradingPost.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a78d0
const char * AdjustPlayerImmediateTradingPost::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IMMEDIATE_TRADING_POST"; }

// Linux XP2 RVA 0x23a78e0
void AdjustPlayerImmediateTradingPost::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
