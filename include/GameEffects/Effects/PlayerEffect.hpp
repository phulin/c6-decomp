#pragma once

#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434d00
struct PlayerEffect : BaseEffect {
    PlayerEffect();
    bool Apply(const ModifierObjectReference&, int) override;
    virtual bool Apply(PlayerReference) = 0;
    bool Remove(const ModifierObjectReference&, int) override;
    virtual bool Remove(PlayerReference);
};

} // namespace GameEffects::Effects
