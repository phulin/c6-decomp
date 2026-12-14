#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Congress/Manager.hpp"

namespace c6 { class Treasury; }
namespace c6::stats { struct Stats; }

namespace c6::congress {

// Arguments use the definition indices and signed Q8 values returned by the
// effect argument processor. The caller supplies the modifier context query.
// Linux XP2 RVA 0x2437270 0x24372a0
struct AddFavor {
    Int amount = 0;
    std::function<bool()> is_emergency{};
    bool Initialize(Int amount_q8 = 0, std::function<bool()> context = {});
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e1900
    static void Construct();
};

// Linux XP2 RVA 0x2437d40
struct AdjustPlayerBuildingFavor {
    Int building = -1, favor = 0;
    bool Initialize(Int building_type = -1, Int favor_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fd470
    static void Construct();
};

// Linux XP2 RVA 0x2437f00
struct AdjustPlayerPolicyFavor {
    Int policy = -1, favor = 0;
    bool Initialize(Int policy_type = -1, Int favor_q8 = 0);
    bool Apply(policies::PlayerPolicies&) const;
    bool Remove(policies::PlayerPolicies&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2601b10
    static void Construct();
};

// Linux XP2 RVA 0x24380e0
struct AdjustPlayerTourismFavor {
    Int tourism = 0, favor = 0;
    bool Initialize(Int tourism_q8 = 0, Int favor_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2606c60
    static void Construct();
};

// Linux XP2 RVA 0x2437970
struct AdjustGovernmentSlotTypeGrantFavor {
    Int slot = -1, amount = 0;
    bool Initialize(Int slot_type = -1, Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f35e0
    static void Construct();
};

// Linux XP2 RVA 0x2438c40
struct PlayerSendOutGoldToEmergenciesOfType {
    Int amount_q8 = 0;
    Hash emergency = UINT32_MAX;
    bool Initialize(Int value_q8 = 0, Hash type = UINT32_MAX);
    bool Apply(const Player&, const emergency::Manager&,
               const std::function<Treasury&(Int target)>& treasury) const;
    bool Remove(const Player&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26211b0
    static void Construct();
};

// Linux XP2 RVA 0x2437dc0
struct AdjustPlayerEmergencyFavorModifier {
    bool member = false, target = false;
    Int amount = 0;
    bool Initialize(bool for_member = false, bool for_target = false, Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fe550
    static void Construct();
};

// Linux XP2 RVA 0x2437e20
struct AdjustPlayerFavorRefundForSuccessfulResolution {
    Int resolution = -1, option = 0, percent = 0;
    bool Initialize(const Manager&, Int type = -1, Int which_effect_q8 = 0, Int percent_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ff570
    static void Construct();
};

struct TrackedArguments {
    Int amount_q8 = 0, divisor_q8 = 256, priority_q8 = 0;
    std::string tooltip{};
};

// Linux XP2 RVA 0x243d760
struct TooltippedTrackedValue {
    Int amount = 0, divisor = 1, priority = 0;
    std::string tooltip{};
    Hash source = 0;
    bool Initialize(const TrackedArguments&);
    [[nodiscard]] Int GetChangeAmount(); // Q8
    void UpdateTrackedValue(stats::Stats&, Int delta_q8) const;

public:
    // XP2 declaration 0x25fdfd0
    static void Construct();
};

// Linux XP2 RVA 0x2437d80 0x2437da0
struct AdjustPlayerDiplomaticVP {
    TooltippedTrackedValue value{};
    bool victory_resolution = false;
    bool Initialize(const TrackedArguments&, bool resolution = false);
    bool Apply(stats::Stats&);
    bool Remove(stats::Stats&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fdf90
    static void Construct();
};

// Linux XP2 RVA 0x2437e00
struct AdjustPlayerExtraFavorPerTurn {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ff010
    static void Construct();
};

// Linux XP2 RVA 0x24380a0
struct AdjustPlayerSuzerainFavorMultiplier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26061a0
    static void Construct();
};

// Linux XP2 RVA 0x2437c20
struct AdjustPlayerAllianceFavorMultiplier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fa430
    static void Construct();
};

// Linux XP2 RVA 0x2437d00
struct AdjustPlayerBidCostModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fc9b0
    static void Construct();
};

// Linux XP2 RVA 0x2438080
struct AdjustPlayerSuzerainFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2605c40
    static void Construct();
};

// Linux XP2 RVA 0x2438000
struct AdjustPlayerSendInfluenceTokenFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(influence::EnvoyPlayer&) const;
    bool Remove(influence::EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26046c0
    static void Construct();
};

// Linux XP2 RVA 0x2438020
struct AdjustPlayerSendTradeRouteFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(trade_operations::BonusFavor&) const;
    bool Remove(trade_operations::BonusFavor&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2604c40
    static void Construct();
};

// Linux XP2 RVA 0x2438100
struct AdjustPlayerTradeRouteByBonusTypeModifier {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26071c0
    static void Construct();
};

} // namespace c6::congress
