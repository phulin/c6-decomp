#pragma once

#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24366b0 0x24366e0 0x2597910
struct AllianceGrantSharedVis : AllianceEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using AllianceEffect::Apply;
    using AllianceEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference, PlayerReference) override;
    bool Remove(PlayerReference, PlayerReference) override;

private:
    ModifierObjectReference m_Owner;
};

// Linux XP2 RVA 0x2435f70 0x2585ab0
struct AdjustPlayerAllAlliancesProvideSharedVis : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bNoPenalties;
};

} // namespace GameEffects::Effects
