#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerGainTilesEnRoute.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGainTilesEnRoute>> autoregAdjustPlayerGainTilesEnRoute;
}
