#include "GameEffects/Effects/AdjustPlayerGainTilesEnRoute.hpp"

#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Trade.hpp"
#include "FixedPointT.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a75e0
const char* AdjustPlayerGainTilesEnRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_GAIN_TILES_EN_ROUTE"; }

// Linux XP2 RVA 0x23a75f0
void AdjustPlayerGainTilesEnRoute::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x258dbb0
AdjustPlayerGainTilesEnRoute::AdjustPlayerGainTilesEnRoute(Simulation::Modifiers::WorldBindings& bindings) : Simulation::Modifiers::PlayerEffectAdapter(bindings) {}

// Linux XP2 RVA 0x2436270
AdjustPlayerGainTilesEnRoute::~AdjustPlayerGainTilesEnRoute() = default;

// Linux XP2 RVA 0x23a7600
bool AdjustPlayerGainTilesEnRoute::Initialize(const Simulation::Modifiers::Definition& definition) {
    GameEffects::ArgumentProcessor arguments(definition, context);
    arguments.functions = data_.functions;
    i_GainTileRadius = FixedPointT<8>::AsInt(arguments.GetNumericValue("GainTileRadius", 0));
    return true;
}

// Linux XP2 RVA 0x23a7680
bool AdjustPlayerGainTilesEnRoute::Apply(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->SetGainTilesEnRouteRadius(i_GainTileRadius);
    return true;
}

// Linux XP2 RVA 0x23a76a0
bool AdjustPlayerGainTilesEnRoute::Remove(const Player& object) {
    auto* player = data_.EditSubject(object);
    auto* state = player ? player->EditTrade() : nullptr;
    if (!state) return false;
    state->SetGainTilesEnRouteRadius(-i_GainTileRadius);
    return true;
}

} // namespace GameEffects::Effects
