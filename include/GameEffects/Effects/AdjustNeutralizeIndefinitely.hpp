#pragma once

#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2435ef0 0x2584530
struct AdjustNeutralizeIndefinitely : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bNeutralizedIndefinitely;
};

} // namespace GameEffects::Effects
