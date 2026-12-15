#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/CityEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436610 0x2436640
struct AdjustUnitStrengthFromCulturalIdentity : BaseEffect {
    AdjustUnitStrengthFromCulturalIdentity();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    // XP2 declaration 0x23a9ca0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;

private:
    bool Adjust(const ModifierObjectReference&, bool removing) const;
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
    ModifierObjectReference m_Owner;
    int m_iMaxAmount;
    int m_iThresholdPercent;
    int m_iCalculatedAmount;
};

} // namespace GameEffects::Effects
