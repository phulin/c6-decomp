#pragma once

#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431f20
struct AdjustMultiplyTreasury {
    std::int32_t percent_q8 = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(GameCore::Player::Treasury&) const;
    bool Remove(GameCore::Player::Treasury&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2491670
    static void Construct();
};

// Linux XP2 RVA 0x24320e0
struct AdjustPlayerGoldInterestPercent {
    std::int32_t percent_q8 = 0;
    bool Initialize(std::optional<std::int32_t> amount_q8);
    bool Apply(GameCore::Player::Treasury&) const;
    bool Remove(GameCore::Player::Treasury&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24961f0
    static void Construct();
};

// Linux XP2 RVA 0x2431da0
struct AdjustGoldDispersal {
    std::int32_t improvement = -1, amount = 0;
    bool Initialize(std::int32_t type, std::optional<std::int32_t> amount_q8);
    bool Apply(GameCore::Player::Treasury&) const;
    bool Remove(GameCore::Player::Treasury&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x248d580
    static void Construct();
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
