#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class IModifierEffect {
public:
    IModifierEffect();
    virtual bool Initialize(const EffectParameters&) = 0;
};

} // namespace GameEffects
