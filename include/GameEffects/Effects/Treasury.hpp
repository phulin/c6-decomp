#pragma once

#include "FixedPointT.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431f20 0x2491670
struct AdjustMultiplyTreasury : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::FixedPoint m_Amount;
};

// Linux XP2 RVA 0x24320e0 0x24961f0
struct AdjustPlayerGoldInterestPercent : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_Percent;
};

// Linux XP2 RVA 0x2431da0 0x248d580
struct AdjustGoldDispersal : public PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ImprovementTypes m_improvement;
    int m_amount;
};

// Linux XP2 RVA 0x24332b0 0x24c08c0
struct AdjustUnitMaintenanceDiscount : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2436680 0x25973b0
struct AdjustWMDMaintenanceModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24325d0 0x24a2780
struct AdjustPlayerUnitUpgradeDiscountPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2437ea0 0x2600af0
struct AdjustPlayerLeviedUnitUpgradeDiscountPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

} // namespace GameEffects::Effects
