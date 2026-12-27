#include "GameEffects/ArgumentProcessor.hpp"
#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerGainTilesEnRoute.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a75e0
const char * AdjustPlayerGainTilesEnRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_GAIN_TILES_EN_ROUTE"; }

// Linux XP2 RVA 0x23a75f0
void AdjustPlayerGainTilesEnRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a7680
bool AdjustPlayerGainTilesEnRoute::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().SetGainTilesEnRouteRadius(i_GainTileRadius);
    return true;
}

// Linux XP2 RVA 0x23a76a0
bool AdjustPlayerGainTilesEnRoute::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().SetGainTilesEnRouteRadius(static_cast<int>(0u - i_GainTileRadius));
    return true;
}

// Linux XP2 RVA 0x23a7600
bool AdjustPlayerGainTilesEnRoute::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    i_GainTileRadius = args.GetNumericValue("GainTileRadius", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>> autoregAdjustPlayerGainTilesEnRoute;
}
