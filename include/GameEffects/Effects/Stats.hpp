#pragma once

#include "FixedPointT.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437fe0
struct AdjustPlayerScienceVPPerTurn : PlayerEffect {
    AdjustPlayerScienceVPPerTurn();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_xAmount;
};

} // namespace GameEffects::Effects
