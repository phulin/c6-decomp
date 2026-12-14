#pragma once

#include "c6/congress/congress.hpp"

namespace c6 { class Treasury; }
namespace c6::stats { struct Stats; }

namespace c6::congress {

// Arguments use the definition indices and signed Q8 values returned by the
// effect argument processor. The caller supplies the modifier context query.
struct AddFavor {
    Int amount = 0;
    std::function<bool()> is_emergency{};
    bool Initialize(Int amount_q8 = 0, std::function<bool()> context = {});
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerBuildingFavor {
    Int building = -1, favor = 0;
    bool Initialize(Int building_type = -1, Int favor_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerPolicyFavor {
    Int policy = -1, favor = 0;
    bool Initialize(Int policy_type = -1, Int favor_q8 = 0);
    bool Apply(policies::PlayerPolicies&) const;
    bool Remove(policies::PlayerPolicies&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerTourismFavor {
    Int tourism = 0, favor = 0;
    bool Initialize(Int tourism_q8 = 0, Int favor_q8 = 0);
    bool Apply(civics::PlayerCulture&) const;
    bool Remove(civics::PlayerCulture&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustGovernmentSlotTypeGrantFavor {
    Int slot = -1, amount = 0;
    bool Initialize(Int slot_type = -1, Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

};

struct PlayerSendOutGoldToEmergenciesOfType {
    Int amount_q8 = 0;
    Hash emergency = UINT32_MAX;
    bool Initialize(Int value_q8 = 0, Hash type = UINT32_MAX);
    bool Apply(const Player&, const emergency::Manager&,
               const std::function<Treasury&(Int target)>& treasury) const;
    bool Remove(const Player&) const;

};

struct AdjustPlayerEmergencyFavorModifier {
    bool member = false, target = false;
    Int amount = 0;
    bool Initialize(bool for_member = false, bool for_target = false, Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerFavorRefundForSuccessfulResolution {
    Int resolution = -1, option = 0, percent = 0;
    bool Initialize(const Manager&, Int type = -1, Int which_effect_q8 = 0, Int percent_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct TrackedArguments {
    Int amount_q8 = 0, divisor_q8 = 256, priority_q8 = 0;
    std::string tooltip{};
};

struct TooltippedTrackedValue {
    Int amount = 0, divisor = 1, priority = 0;
    std::string tooltip{};
    Hash source = 0;
    bool Initialize(const TrackedArguments&);
    [[nodiscard]] Int GetChangeAmount(); // Q8
    void UpdateTrackedValue(stats::Stats&, Int delta_q8) const;

};

struct AdjustPlayerDiplomaticVP {
    TooltippedTrackedValue value{};
    bool victory_resolution = false;
    bool Initialize(const TrackedArguments&, bool resolution = false);
    bool Apply(stats::Stats&);
    bool Remove(stats::Stats&) const;

};

struct AdjustPlayerExtraFavorPerTurn {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerSuzerainFavorMultiplier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerAllianceFavorMultiplier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerBidCostModifier {
    Int amount = 0;
    bool Initialize(Int amount_q8 = 0);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerSuzerainFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerSendInfluenceTokenFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(influence::EnvoyPlayer&) const;
    bool Remove(influence::EnvoyPlayer&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerSendTradeRouteFavorByBonusType {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(trade_operations::BonusFavor&) const;
    bool Remove(trade_operations::BonusFavor&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustPlayerTradeRouteByBonusTypeModifier {
    Int amount = 0, bonus = -1;
    bool Initialize(Int amount_q8 = 0, Int bonus_type = -1);
    bool Apply(Player&) const;
    bool Remove(Player&) const;
    [[nodiscard]] bool SupportsRemove() const;

};

} // namespace c6::congress
