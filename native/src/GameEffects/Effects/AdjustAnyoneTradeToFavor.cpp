#include "GameEffects/Effects/AdjustAnyoneTradeToFavor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cdbf0
const char * AdjustAnyoneTradeToFavor::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ANYONE_TRADE_TO_FAVOR"; }

// Linux XP2 RVA 0x23cdc00
void AdjustAnyoneTradeToFavor::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects
