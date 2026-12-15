#pragma once

#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2434a70
struct GrantYieldPerExcessLuxuries : CityEffect {
    GrantYieldPerExcessLuxuries();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
};

} // namespace GameEffects::Effects
