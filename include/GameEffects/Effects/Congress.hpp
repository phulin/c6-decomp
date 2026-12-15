#pragma once

#include "GameEffects/Effects/PlayerEffect.hpp"

#include "GameCore/Congress/Manager.hpp"

namespace GameCore::Player { struct Stats; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437270 0x24372a0 0x25e1900
struct AddFavor : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
    GameEffects::ModifierObjectReference m_Owner;
};

// Linux XP2 RVA 0x2437d40 0x25fd470
struct AdjustPlayerBuildingFavor : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::BuildingTypes m_eBuilding;
    int m_iFavor;
};

// Linux XP2 RVA 0x2437f00 0x2601b10
struct AdjustPlayerPolicyFavor : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::PolicyTypes m_ePolicy;
    int m_iFavor;
};

// Linux XP2 RVA 0x24380e0 0x2606c60
struct AdjustPlayerTourismFavor : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iTourism;
    int m_iFavor;
};

// Linux XP2 RVA 0x2437970 0x25f35e0
struct AdjustGovernmentSlotTypeGrantFavor : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GovernmentSlotTypes m_GovernmentSlotType;
    int m_Amount;
};

// Linux XP2 RVA 0x2438c40 0x26211b0
struct PlayerSendOutGoldToEmergenciesOfType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::FixedPoint m_xAmount;
    GameCore::EmergencyTypes m_eEmergency;
};

// Linux XP2 RVA 0x2437dc0 0x25fe550
struct AdjustPlayerEmergencyFavorModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    bool m_AffectsTarget;
    bool m_AffectsMember;
    int m_iAmount;
};

// Linux XP2 RVA 0x2437e20 0x25ff570
struct AdjustPlayerFavorRefundForSuccessfulResolution : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::ResolutionTypes m_eResolution;
    int m_iWhichEffect;
    int m_iPercent;
};

} // namespace GameEffects::Effects

namespace Simulation::Congress {

struct TrackedArguments {
    Int amount_q8 = 0, divisor_q8 = 256, priority_q8 = 0;
    std::string tooltip{};
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x243d760
struct TooltippedTrackedValue {
    Simulation::Congress::Int amount = 0, divisor = 1, priority = 0;
    std::string tooltip{};
    Simulation::Congress::Hash source = 0;
    bool Initialize(const Simulation::Congress::TrackedArguments&);
    [[nodiscard]] Simulation::Congress::Int GetChangeAmount(); // Q8
    void UpdateTrackedValue(GameCore::Player::Stats&, Simulation::Congress::Int delta_q8) const;

public:
    // XP2 declaration 0x25fdfd0
    static void Construct();
};

// Linux XP2 RVA 0x2437d80 0x2437da0
struct AdjustPlayerDiplomaticVP {
    TooltippedTrackedValue value{};
    bool victory_resolution = false;
    bool Initialize(const Simulation::Congress::TrackedArguments&, bool resolution = false);
    bool Apply(GameCore::Player::Stats&);
    bool Remove(GameCore::Player::Stats&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fdf90
    static void Construct();
};

// Linux XP2 RVA 0x2437e00 0x25ff010
struct AdjustPlayerExtraFavorPerTurn : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24380a0 0x26061a0
struct AdjustPlayerSuzerainFavorMultiplier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2437c20 0x25fa430
struct AdjustPlayerAllianceFavorMultiplier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2437d00 0x25fc9b0
struct AdjustPlayerBidCostModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2438080 0x2605c40
struct AdjustPlayerSuzerainFavorByBonusType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2438000 0x26046c0
struct AdjustPlayerSendInfluenceTokenFavorByBonusType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2438020 0x2604c40
struct AdjustPlayerSendTradeRouteFavorByBonusType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2438100 0x26071c0
struct AdjustPlayerTradeRouteByBonusTypeModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
};

} // namespace GameEffects::Effects
