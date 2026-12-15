#pragma once

#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434e30
struct UnitEffect : BaseEffect {
    UnitEffect();
    bool Apply(const ModifierObjectReference&, int) override;
    virtual bool Apply(UnitReference) = 0;
    bool Remove(const ModifierObjectReference&, int) override;
    virtual bool Remove(UnitReference);
};

} // namespace GameEffects::Effects
