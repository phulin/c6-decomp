#pragma once

#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// The argument processor supplies resolved Amount (Q8), YieldType and player interface values.
// Linux XP2 RVA 0x2431f00
struct AdjustInfluencePointsPerTurn {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24910e0
    static void Construct();
};

// Linux XP2 RVA 0x2435d80
struct AdjustDisableInfluence {
    bool disable = false;
    bool Initialize(std::optional<bool> value);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2580e70
    static void Construct();
};

// Linux XP2 RVA 0x24321d0
struct AdjustPlayerLevyDiscount {
    Simulation::Influence::Id percent = 0;
    bool Initialize(Simulation::Influence::Id percent_q8 = 0);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24982e0
    static void Construct();
};

// Linux XP2 RVA 0x2436930 0x2436960
struct AlliancePlayersShareSuzerain {
    Simulation::Modifiers::Object owner{};
    bool Initialize(Simulation::Modifiers::Object);
    bool Apply(Simulation::Influence::EnvoyOrders&, const Simulation::Modifiers::Collections::DiplomaticRoster&) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, const Simulation::Modifiers::Collections::DiplomaticRoster&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x259a430
    static void Construct();
};

// Linux XP2 RVA 0x2438060
struct AdjustPlayerSuzerainBonusDisabled {
    bool Initialize();
    bool Apply(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26056e0
    static void Construct();
};

// Linux XP2 RVA 0x2432230
struct AdjustPlayerOpenBordersFromInfluence {
    Simulation::Influence::Id other = Simulation::Influence::none;
    bool Initialize(std::optional<Simulation::Influence::Id> player);
    bool Apply(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;
    bool Remove(Simulation::Influence::EnvoyOrders&, Simulation::Influence::Id owner) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2499300
    static void Construct();
};

// Linux XP2 RVA 0x2431a60
struct AdjustDuplicateFirstInfluenceToken {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2486450
    static void Construct();
};

// Linux XP2 RVA 0x2432410
struct AdjustPlayerTokenOnFirstMeeting {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249dac0
    static void Construct();
};

// Linux XP2 RVA 0x2432430
struct AdjustPlayerTokenOnTradeRouteStarted {
    Simulation::Influence::Id amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;
    bool Remove(GameCore::Player::Influence&, const Simulation::Influence::Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x249e020
    static void Construct();
};

// Linux XP2 RVA 0x2431a80 0x24869b0
struct AdjustDuplicateInfluenceTokenWhenRivalGovernment : PlayerEffect {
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

// Linux XP2 RVA 0x2431aa0 0x2486f10
struct AdjustDuplicateInfluenceTokenWhenTradeRouteTo : PlayerEffect {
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

// Linux XP2 RVA 0x2435e50 0x2582a10
struct AdjustDuplicateInfluenceTokenWhenSameReligion : PlayerEffect {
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

// Linux XP2 RVA 0x2432700
struct AdjustPlayerYieldChangePerTributary {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a5610
    static void Construct();
};

// Linux XP2 RVA 0x2432720
struct AdjustPlayerYieldChangePerUsedInfluenceToken {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a5b70
    static void Construct();
};

// Linux XP2 RVA 0x2432760
struct AdjustPlayerYieldModifierPerTributary {
    Simulation::Influence::Id yield = 0, amount = 0;
    bool Initialize(std::optional<Simulation::Influence::Id> definition, std::optional<Simulation::Influence::Id> amount_q8);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a6630
    static void Construct();
};

} // namespace GameEffects::Effects
