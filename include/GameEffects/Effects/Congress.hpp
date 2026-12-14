#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Congress/Manager.hpp"

namespace GameCore::Player {

class Treasury;

struct Stats;

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Arguments use the definition indices and signed Q8 values returned by the
// effect argument processor. The caller supplies the modifier context query.
// Linux XP2 RVA 0x2437270 0x24372a0
struct AddFavor {
    Simulation::Congress::Int amount = 0;
    std::function<bool()> is_emergency{};
    bool Initialize(Simulation::Congress::Int amount_q8 = 0, std::function<bool()> context = {});
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e1900
    static void Construct();
};

// Linux XP2 RVA 0x2437d40
struct AdjustPlayerBuildingFavor {
    Simulation::Congress::Int building = -1, favor = 0;
    bool Initialize(Simulation::Congress::Int building_type = -1, Simulation::Congress::Int favor_q8 = 0);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fd470
    static void Construct();
};

// Linux XP2 RVA 0x2437f00
struct AdjustPlayerPolicyFavor {
    Simulation::Congress::Int policy = -1, favor = 0;
    bool Initialize(Simulation::Congress::Int policy_type = -1, Simulation::Congress::Int favor_q8 = 0);
    bool Apply(Simulation::Policies::PlayerPolicies&) const;
    bool Remove(Simulation::Policies::PlayerPolicies&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2601b10
    static void Construct();
};

// Linux XP2 RVA 0x24380e0
struct AdjustPlayerTourismFavor {
    Simulation::Congress::Int tourism = 0, favor = 0;
    bool Initialize(Simulation::Congress::Int tourism_q8 = 0, Simulation::Congress::Int favor_q8 = 0);
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2606c60
    static void Construct();
};

// Linux XP2 RVA 0x2437970
struct AdjustGovernmentSlotTypeGrantFavor {
    Simulation::Congress::Int slot = -1, amount = 0;
    bool Initialize(Simulation::Congress::Int slot_type = -1, Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25f35e0
    static void Construct();
};

// Linux XP2 RVA 0x2438c40
struct PlayerSendOutGoldToEmergenciesOfType {
    Simulation::Congress::Int amount_q8 = 0;
    Simulation::Congress::Hash emergency = UINT32_MAX;
    bool Initialize(Simulation::Congress::Int value_q8 = 0, Simulation::Congress::Hash type = UINT32_MAX);
    bool Apply(const GameCore::Player::Congress&, const GameCore::Emergency::Manager&,
               const std::function<GameCore::Player::Treasury&(Simulation::Congress::Int target)>& treasury) const;
    bool Remove(const GameCore::Player::Congress&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26211b0
    static void Construct();
};

// Linux XP2 RVA 0x2437dc0
struct AdjustPlayerEmergencyFavorModifier {
    bool member = false, target = false;
    Simulation::Congress::Int amount = 0;
    bool Initialize(bool for_member = false, bool for_target = false, Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fe550
    static void Construct();
};

// Linux XP2 RVA 0x2437e20
struct AdjustPlayerFavorRefundForSuccessfulResolution {
    Simulation::Congress::Int resolution = -1, option = 0, percent = 0;
    bool Initialize(const GameCore::Congress::Manager&, Simulation::Congress::Int type = -1, Simulation::Congress::Int which_effect_q8 = 0, Simulation::Congress::Int percent_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ff570
    static void Construct();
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

// Linux XP2 RVA 0x2437e00
struct AdjustPlayerExtraFavorPerTurn {
    Simulation::Congress::Int amount = 0;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25ff010
    static void Construct();
};

// Linux XP2 RVA 0x24380a0
struct AdjustPlayerSuzerainFavorMultiplier {
    Simulation::Congress::Int amount = 0;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26061a0
    static void Construct();
};

// Linux XP2 RVA 0x2437c20
struct AdjustPlayerAllianceFavorMultiplier {
    Simulation::Congress::Int amount = 0;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fa430
    static void Construct();
};

// Linux XP2 RVA 0x2437d00
struct AdjustPlayerBidCostModifier {
    Simulation::Congress::Int amount = 0;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25fc9b0
    static void Construct();
};

// Linux XP2 RVA 0x2438080
struct AdjustPlayerSuzerainFavorByBonusType {
    Simulation::Congress::Int amount = 0, bonus = -1;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0, Simulation::Congress::Int bonus_type = -1);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2605c40
    static void Construct();
};

// Linux XP2 RVA 0x2438000
struct AdjustPlayerSendInfluenceTokenFavorByBonusType {
    Simulation::Congress::Int amount = 0, bonus = -1;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0, Simulation::Congress::Int bonus_type = -1);
    bool Apply(Simulation::Influence::EnvoyPlayer&) const;
    bool Remove(Simulation::Influence::EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26046c0
    static void Construct();
};

// Linux XP2 RVA 0x2438020
struct AdjustPlayerSendTradeRouteFavorByBonusType {
    Simulation::Congress::Int amount = 0, bonus = -1;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0, Simulation::Congress::Int bonus_type = -1);
    bool Apply(Simulation::TradeOperations::BonusFavor&) const;
    bool Remove(Simulation::TradeOperations::BonusFavor&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2604c40
    static void Construct();
};

// Linux XP2 RVA 0x2438100
struct AdjustPlayerTradeRouteByBonusTypeModifier {
    Simulation::Congress::Int amount = 0, bonus = -1;
    bool Initialize(Simulation::Congress::Int amount_q8 = 0, Simulation::Congress::Int bonus_type = -1);
    bool Apply(GameCore::Player::Congress&) const;
    bool Remove(GameCore::Player::Congress&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26071c0
    static void Construct();
};

} // namespace GameEffects::Effects
