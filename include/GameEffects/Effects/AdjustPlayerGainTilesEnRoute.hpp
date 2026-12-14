#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustPlayerGainTilesEnRoute : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustPlayerGainTilesEnRoute(c6::modifiers::WorldBindings& bindings);
    ~AdjustPlayerGainTilesEnRoute() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player& object) override;
    bool Remove(const Player& object) override;
private:
    int i_GainTileRadius;  // 0x8
};

} // namespace GameEffects::Effects
