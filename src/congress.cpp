#include "c6/congress.hpp"

#include "c6/civics.hpp"
#include "c6/climate.hpp"
#include "c6/congress_effects.hpp"
#include "c6/emergency.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/pillage.hpp"
#include "c6/policies.hpp"
#include "c6/relations.hpp"
#include "c6/starting_grants.hpp"
#include "c6/stats.hpp"
#include "c6/trade.hpp"
#include "c6/trade_operations.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace c6::congress {
namespace {
using world::Congress;

// Native integer instructions discard the high bits before any division.
Int add(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
Int sub(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) - b); }
Int mul(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) * b); }
Int magnitude(Int n) { return n < 0 ? sub(0, n) : n; }
bool in_range(Int player) { return player >= 0 && player < 64; }

Int lookup(const std::map<Int, Int>& amounts, Int key) {
    const auto it = amounts.find(key);
    return it == amounts.end() ? 0 : it->second;
}

Int penalty(Int balance, Penalty rules) {
    if (!rules.divisor) throw std::invalid_argument("zero favor divisor");
    const auto value = static_cast<Int>(std::int64_t{balance} / rules.divisor);
    return std::min(std::max(value, rules.minimum), rules.maximum);
}

void emit(Manager& manager, Signal signal, Int value = -1) {
    if (manager.signal) manager.signal(signal, value);
}

template<class T>
const T* find_definition(const std::vector<T>& definitions, Int id) {
    for (const auto& d : definitions) if (d.id == id) return &d;
    for (const auto& d : definitions) if (d.hash == static_cast<Hash>(id)) return &d;
    return nullptr;
}
} // namespace

// Linux XP2 RVA 0x23dd6c0
bool PlayerSendOutGoldToEmergenciesOfType::Initialize(Int value_q8, Hash type) {
    amount_q8 = value_q8;
    emergency = type;
    return true;
}

// Linux XP2 RVA 0x23dd780
bool PlayerSendOutGoldToEmergenciesOfType::Apply(const Player& player, const emergency::Manager& manager,
                                                const std::function<Treasury&(Int)>& treasury) const {
    std::vector<const Emergency*> current;
    manager.congress.emergencies.GetCurrentEmergencies(current, manager.congress.current_turn);
    for (const auto* e : current) {
        if (e->GetTarget() == -1 || !e->ContainsPlayerID(player.id) || e->GetTarget() == player.id) continue;
        if (e->GetType() != manager.FindEmergencyIndex(emergency)) continue;
        treasury(e->GetTarget()).ChangeGoldBalance(amount_q8);
    }
    return true;
}

// Linux XP2 RVA 0x23dd8f0
bool PlayerSendOutGoldToEmergenciesOfType::Remove(const Player&) const { return true; }

// Linux XP2 RVA 0x2a66450
void Player::Initialize(Int owner, bool participant, BonusTables tables) {
    id = owner;
    archive_id = participant ? 0x540000u | static_cast<std::uint16_t>(id) : UINT32_MAX;
    Reset(tables);
}

// Linux XP2 RVA 0x2a664f0
void Player::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2a66500
void Player::Reset(BonusTables tables) {
    refunds.clear();
    const auto reset = [](auto& entries, Hash count) {
        entries.clear();
        for (Hash i = 0; i < count; ++i) entries.emplace(i, 0);
    };
    reset(bonus_percent, tables.minor_bonus_count);
    tables.envoys.favor_by_bonus.assign(tables.minor_bonus_count, 0);
    reset(tables.routes.by_bonus, tables.minor_bonus_count);
    reset(slot_favor, tables.government_slot_count);
    trade_route_modifier.assign(tables.minor_bonus_count, 0);
}

// Linux XP2 RVA 0x2a67120
void Player::ChangeWantsCongressToMeet(bool value) {
    wants_meeting = value;
    if (report) report(0x23aceece);
}

// Linux XP2 RVA 0x2b59780
void Player::SetLastTurnConsideredCongress(Int turn) { last_considered = turn; }

// Linux XP2 RVA 0x2d2b2d0
Int Player::GetLastTurnConsideredCongress() const { return last_considered; }

// Linux XP2 RVA 0x2b59790
void Player::SetCongressCompletedTurn(Int turn) { completed_turn = turn; }

// Linux XP2 RVA 0x2d2af20
Int Player::GetCongressCompletedTurn() const { return completed_turn; }

// Linux XP2 RVA 0x27e3610
Int Player::GetDiplomaticFavorEnteringCongress() const { return entering_favor; }

// Linux XP2 RVA 0x242c1b0
void Player::ChangeBidCostModifier(Int amount) { bid_cost_modifier = add(bid_cost_modifier, amount); }

// Linux XP2 RVA 0x242c340
void Player::ChangeExtraFavorPerTurn(Int amount) { extra_favor = add(extra_favor, amount); }

// Linux XP2 RVA 0x2a677a0
Int Player::GetExtraFavorPerTurn() const { return extra_favor; }

// Linux XP2 RVA 0x242c010
void Player::ChangeAllianceFavorMultiplier(Int amount) { alliance_multiplier = add(alliance_multiplier, amount); }

// Linux XP2 RVA 0x2ab88b0
Int Player::GetAllianceFavorMultiplier() const { return alliance_multiplier; }

// Linux XP2 RVA 0x242c930
void Player::ChangeSuzerainFavorMultiplier(Int amount) { suzerain_multiplier = add(suzerain_multiplier, amount); }

// Linux XP2 RVA 0x2c4f010
Int Player::GetSuzerainFavorMultiplier() const { return suzerain_multiplier; }

// Linux XP2 RVA 0x242c8f0
void Player::ChangeSuzerainFavorByBonusType(Int bonus, Int amount) {
    auto& value = bonus_percent[bonus];
    value = add(value, amount);
}

// Linux XP2 RVA 0x2c4f020
Int Player::GetSuzerainFavorByBonusType(Int bonus) const { return lookup(bonus_percent, bonus); }

// Linux XP2 RVA 0x242c9b0
void Player::ChangeSendTradeRouteByBonusTypeModifier(Int bonus, Int amount) {
    auto& value = trade_route_modifier.at(bonus);
    value = add(value, amount);
}

// Linux XP2 RVA 0x2c0d770
Int Player::GetSendTradeRouteByBonusTypeModifier(Int bonus) const { return trade_route_modifier.at(bonus); }

// Linux XP2 RVA 0x242b8a0
void Player::ChangeFavorFromGovernmentSlots(Int amount, Int slot) {
    auto& value = slot_favor[slot];
    value = add(value, amount);
}

// Linux XP2 RVA 0x2a677b0
Int Player::GetFavorFromGovernmentSlots(Int slot) const { return lookup(slot_favor, slot); }

// Linux XP2 RVA 0x242c2e0
void Player::ChangeEmergencyMemberFavorModifier(Int amount) { emergency_member = add(emergency_member, amount); }

// Linux XP2 RVA 0x242ad30
Int Player::GetEmergencyMemberFavorModifier() const { return emergency_member; }

// Linux XP2 RVA 0x242c300
void Player::ChangeEmergencyTargetFavorModifier(Int amount) { emergency_target = add(emergency_target, amount); }

// Linux XP2 RVA 0x2be5c60
Int Player::GetEmergencyTargetFavorModifier() const { return emergency_target; }

// Linux XP2 RVA 0x2a66690
void Player::DoTurn() {
    const auto delta = sub(victory_points_q8 >> 8, reported_points);
    if (!delta) return;
    if (notify_points) notify_points(id, delta);
    reported_points = add(reported_points, delta);
}

// Linux XP2 RVA 0x2a667f0
void Player::ChangeDiplomaticFavor(Int amount, Int reason) {
    favor = std::max(0, add(favor, amount));
    if (amount > 0) favor_earned = add(favor_earned, amount);
    if (favor_changed) favor_changed(id, amount, reason);
}

// Linux XP2 RVA 0x2c4f0d0
void Player::StoreDiplomaticFavorEnteringCongress() {
    entering_favor = favor;
}

// Linux XP2 RVA 0x2c4ad00
void Manager::StoreFavorEnteringCongress() {
    for (Int id : alive_majors) players.at(id).StoreDiplomaticFavorEnteringCongress();
}

// Linux XP2 RVA 0x2c4a980
Int Manager::CalculateSuzerainFavor(Int id) const {
    const auto& p = players.at(id);
    Int total = 0;
    for (const auto& minor : alive_influence) {
        if (minor.suzerain != id) continue;
        auto percent = add(100, p.GetSuzerainFavorMultiplier());
        if (minor.bonus != -1) percent = add(percent, p.GetSuzerainFavorByBonusType(minor.bonus));
        total = add(total, mul(percent, rules.suzerain) / 100);
    }
    return total;
}

// Linux XP2 RVA 0x2c4aa80
Int Manager::CalculateGrievancesFavor(Int id) const {
    Int balance = rules.grievances_start;
    for (Int other : alive_majors) {
        if (other == id) continue;
        balance = sub(balance, relations
            ? relations->player(other).GetGrievancesFromPlayer(id, *relations)
            : lookup(players.at(other).grievances_from, id));
    }
    return penalty(balance, rules.grievances);
}

// Linux XP2 RVA 0x2c4ab50
Int Manager::CalculateCO2Favor(Int id) const {
    if (climate) {
        const Int average = climate->GetLastTurnAverageCO2();
        const Int current = climate->GetPlayerThisTurnCO2(id);
        const Int previous = climate->GetPlayerLastTurnCO2(id);
        return penalty(add(sub(average, current), previous), rules.co2);
    }
    const auto& p = players.at(id);
    return penalty(add(sub(average_last_co2, p.this_co2), p.last_co2), rules.co2);
}

// Linux XP2 RVA 0x2c4abd0
Int Manager::CalculateOriginalCapitalFavor(Int id) const {
    Int count = 0;
    for (const auto& c : players.at(id).cities) {
        if (c.original_capital && c.original_owner != id && c.original_major) ++count;
    }
    return mul(count, rules.owned_capital);
}

// Linux XP2 RVA 0x2a668c0
Favor Player::GetDiplomaticFavorPerTurn(const Manager& manager, bool detailed) const {
    Favor result;
    auto step = [&](Source source, Int amount) {
        const Int q8 = mul(amount, 256);
        result.value_q8 = add(result.value_q8, q8);
        if (detailed) result.steps_q8.emplace_back(source, q8);
    };
    step(Source::baseline, manager.rules.baseline);
    step(Source::extra, GetExtraFavorPerTurn());
    step(Source::suzerain, manager.CalculateSuzerainFavor(id));
    step(Source::tourism, culture && visitor_stats
        ? culture->GetTourismIntoFavorCalculated(*visitor_stats) : tourism);
    step(Source::policies, current_policies ? current_policies->CalcFavorPerTurnFromCurrentPolicies() : policies);
    step(Source::buildings, culture && visitor_stats
        ? culture->CalcFavorPerTurnFromCurrentBuildings(*visitor_stats, building_count) : buildings);
    step(Source::co2, manager.CalculateCO2Favor(id));
    step(Source::grievances, manager.CalculateGrievancesFavor(id));
    step(Source::capitals, manager.CalculateOriginalCapitalFavor(id));
    if (government != -1 && !anarchy) {
        Int amount = government_favor;
        for (const auto& [slot, rate] : slot_favor) {
            if (rate <= 0) continue;
            const Int count = current_policies ? current_policies->GetNumPolicySlotsSpecificType(slot)
                                               : lookup(slot_counts, slot);
            amount = add(amount, mul(GetFavorFromGovernmentSlots(slot), count));
        }
        if (amount > 0) step(Source::government, amount);
    }
    step(Source::trade, manager.routes
        ? manager.routes->players.at(id).CalcFavorPerTurnFromTradePartners(*manager.routes, manager.favor_per_partner)
        : trade);
    if (const auto* relations = manager.relations) {
        const auto& diplo = relations->player(id);
        step(Source::alliances, diplo.CalcFavorPerTurnFromAlliances(
            *relations, manager.alive_majors, *this, manager.rules.alliance));
        step(Source::delegation, diplo.CalculateFavorPerDelegation(*relations, manager.alive_majors));
        step(Source::embassy, diplo.CalculateFavorPerEmbassy(*relations, manager.alive_majors));
    } else {
        step(Source::alliances, alliances);
        step(Source::delegation, delegation);
        step(Source::embassy, embassy);
    }
    return result;
}

// Linux XP2 RVA 0x2a66e60
Int Player::GetResolutionEffectRefundPercent(Int resolution, Int option) const {
    Int total = 0;
    for (const auto& row : refunds) {
        if (row.resolution == resolution && row.option == option) total = add(total, row.percent);
    }
    return std::clamp(total, 0, 100);
}

// Linux XP2 RVA 0x2a66ed0
void Player::ChangeResolutionEffectRefundPercent(Int resolution, Int option, Int amount) {
    for (auto& row : refunds) {
        if (row.resolution == resolution && row.option == option) {
            row.percent = add(row.percent, amount);
            return;
        }
    }
    refunds.push_back({resolution, option, amount});
}

// Linux XP2 RVA 0x23cc800
bool AddFavor::Initialize(Int amount_q8, std::function<bool()> context) {
    amount = amount_q8 >> 8;
    is_emergency = std::move(context);
    return true;
}

// Linux XP2 RVA 0x23cc8d0
bool AddFavor::Apply(Player& player) const {
    const Int delta = is_emergency && is_emergency()
        ? mul(amount, add(100, player.GetEmergencyMemberFavorModifier())) / 100 : amount;
    player.ChangeDiplomaticFavor(delta, -1);
    return true;
}

// Linux XP2 RVA 0x23cc970
bool AddFavor::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x23cc980
bool AddFavor::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d3030
bool AdjustPlayerBuildingFavor::Initialize(Int building_type, Int favor_q8) {
    building = building_type;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d30f0
bool AdjustPlayerBuildingFavor::Apply(civics::PlayerCulture& culture) const {
    const auto current = culture.GetFavorPerTurnFromBuilding(building);
    culture.SetFavorPerTurnFromBuilding(building, add(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d3130
bool AdjustPlayerBuildingFavor::Remove(civics::PlayerCulture& culture) const {
    const auto current = culture.GetFavorPerTurnFromBuilding(building);
    culture.SetFavorPerTurnFromBuilding(building, sub(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d3170
bool AdjustPlayerBuildingFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3ff0
bool AdjustPlayerPolicyFavor::Initialize(Int policy_type, Int favor_q8) {
    policy = policy_type;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d40b0
bool AdjustPlayerPolicyFavor::Apply(policies::PlayerPolicies& policies) const {
    const auto current = policies.GetFavorPerTurnFromPolicy(policy);
    policies.SetFavorPerTurnFromPolicy(policy, add(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d40f0
bool AdjustPlayerPolicyFavor::Remove(policies::PlayerPolicies& policies) const {
    const auto current = policies.GetFavorPerTurnFromPolicy(policy);
    policies.SetFavorPerTurnFromPolicy(policy, sub(current, favor));
    return true;
}

// Linux XP2 RVA 0x23d4130
bool AdjustPlayerPolicyFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5530
bool AdjustPlayerTourismFavor::Initialize(Int tourism_q8, Int favor_q8) {
    tourism = tourism_q8 >> 8;
    favor = favor_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5600
bool AdjustPlayerTourismFavor::Apply(civics::PlayerCulture& culture) const {
    culture.AddTourismIntoFavor(tourism, favor);
    return true;
}

// Linux XP2 RVA 0x23d5620
bool AdjustPlayerTourismFavor::Remove(civics::PlayerCulture& culture) const {
    culture.RemoveTourismIntoFavor(tourism, favor);
    return true;
}

// Linux XP2 RVA 0x23d5640
bool AdjustPlayerTourismFavor::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d0910
bool AdjustGovernmentSlotTypeGrantFavor::Initialize(Int slot_type, Int amount_q8) {
    slot = slot_type;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d09d0
bool AdjustGovernmentSlotTypeGrantFavor::Apply(Player& player) const {
    player.ChangeFavorFromGovernmentSlots(amount, slot);
    return true;
}

// Linux XP2 RVA 0x23d0a00
bool AdjustGovernmentSlotTypeGrantFavor::Remove(Player& player) const {
    player.ChangeFavorFromGovernmentSlots(sub(0, amount), slot);
    return true;
}

// Linux XP2 RVA 0x23d3430
bool AdjustPlayerEmergencyFavorModifier::Initialize(bool for_member, bool for_target, Int amount_q8) {
    member = for_member;
    target = for_target;
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d3510
bool AdjustPlayerEmergencyFavorModifier::Apply(Player& player) const {
    if (member) player.ChangeEmergencyMemberFavorModifier(amount);
    if (target) player.ChangeEmergencyTargetFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d3570
bool AdjustPlayerEmergencyFavorModifier::Remove(Player& player) const {
    // Both branches pass the original signed amount on removal as well.
    if (member) player.ChangeEmergencyMemberFavorModifier(amount);
    if (target) player.ChangeEmergencyTargetFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d35d0
bool AdjustPlayerEmergencyFavorModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d3840
bool AdjustPlayerFavorRefundForSuccessfulResolution::Initialize(
    const Manager& manager, Int type, Int which_effect_q8, Int percent_q8) {
    resolution = type;
    option = which_effect_q8 >> 8;
    // The native scan ends at a matching effect or the end. Both paths,
    // including a missing definition, continue to read Percent.
    if (const auto* definition = find_definition(manager.definitions, resolution)) {
        for (const auto& effect : definition->effects)
            if (effect.option == option) break;
    }
    percent = percent_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d39c0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Apply(Player& player) const {
    player.ChangeResolutionEffectRefundPercent(resolution, option, percent);
    return true;
}

// Linux XP2 RVA 0x23d39f0
bool AdjustPlayerFavorRefundForSuccessfulResolution::Remove(Player& player) const {
    player.ChangeResolutionEffectRefundPercent(resolution, option, sub(0, percent));
    return true;
}

// Linux XP2 RVA 0x23d3a20
bool AdjustPlayerFavorRefundForSuccessfulResolution::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2371690
bool TooltippedTrackedValue::Initialize(const TrackedArguments& arguments) {
    amount = arguments.amount_q8 >> 8;
    divisor = arguments.divisor_q8 >> 8;
    priority = arguments.priority_q8 >> 8;
    tooltip = arguments.tooltip;
    source = initialization::MakeHash(tooltip.c_str());
    return true;
}

// Linux XP2 RVA 0x2371940
Int TooltippedTrackedValue::GetChangeAmount() {
    if (!divisor) divisor = 1;
    return mul(amount / divisor, 256);
}

// Linux XP2 RVA 0x2371890
void TooltippedTrackedValue::UpdateTrackedValue(stats::Stats& stats, Int delta_q8) const {
    if (delta_q8) stats.AddDiplomaticStep(source, priority, delta_q8);
}

// Linux XP2 RVA 0x23d3390
bool AdjustPlayerDiplomaticVP::Initialize(const TrackedArguments& arguments, bool resolution) {
    value.Initialize(arguments);
    victory_resolution = resolution;
    return true;
}

// Linux XP2 RVA 0x23d32f0
bool AdjustPlayerDiplomaticVP::Apply(stats::Stats& stats) {
    value.UpdateTrackedValue(stats, value.GetChangeAmount());
    stats.SendDiploVPSignal(value.GetChangeAmount() >> 8, victory_resolution);
    return true;
}

// Linux XP2 RVA 0x23d3380
bool AdjustPlayerDiplomaticVP::Remove(stats::Stats&) const { return false; }

// Linux XP2 RVA 0x23d3730
bool AdjustPlayerExtraFavorPerTurn::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d37b0
bool AdjustPlayerExtraFavorPerTurn::Apply(Player& player) const {
    player.ChangeExtraFavorPerTurn(amount);
    return true;
}

// Linux XP2 RVA 0x23d37e0
bool AdjustPlayerExtraFavorPerTurn::Remove(Player& player) const {
    player.ChangeExtraFavorPerTurn(sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d3810
bool AdjustPlayerExtraFavorPerTurn::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5300
bool AdjustPlayerSuzerainFavorMultiplier::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d5380
bool AdjustPlayerSuzerainFavorMultiplier::Apply(Player& player) const {
    player.ChangeSuzerainFavorMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23d53b0
bool AdjustPlayerSuzerainFavorMultiplier::Remove(Player& player) const {
    player.ChangeSuzerainFavorMultiplier(sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d53e0
bool AdjustPlayerSuzerainFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d25c0
bool AdjustPlayerAllianceFavorMultiplier::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2640
bool AdjustPlayerAllianceFavorMultiplier::Apply(Player& player) const {
    player.ChangeAllianceFavorMultiplier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2670
bool AdjustPlayerAllianceFavorMultiplier::Remove(Player& player) const {
    player.ChangeAllianceFavorMultiplier(sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d26a0
bool AdjustPlayerAllianceFavorMultiplier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2d20
bool AdjustPlayerBidCostModifier::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d2da0
bool AdjustPlayerBidCostModifier::Apply(Player& player) const {
    player.ChangeBidCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d2dd0
bool AdjustPlayerBidCostModifier::Remove(Player& player) const {
    player.ChangeBidCostModifier(sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d2e00
bool AdjustPlayerBidCostModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d51b0
bool AdjustPlayerSuzerainFavorByBonusType::Initialize(Int amount_q8, Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d5270
bool AdjustPlayerSuzerainFavorByBonusType::Apply(Player& player) const {
    player.ChangeSuzerainFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d52a0
bool AdjustPlayerSuzerainFavorByBonusType::Remove(Player& player) const {
    player.ChangeSuzerainFavorByBonusType(bonus, sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d52d0
bool AdjustPlayerSuzerainFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4db0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Initialize(Int amount_q8, Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d4e70
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Apply(influence::EnvoyPlayer& player) const {
    player.ChangeSendInfluenceTokenFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d4ea0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::Remove(influence::EnvoyPlayer& player) const {
    player.ChangeSendInfluenceTokenFavorByBonusType(bonus, sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d4ed0
bool AdjustPlayerSendInfluenceTokenFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d4f00
bool AdjustPlayerSendTradeRouteFavorByBonusType::Initialize(Int amount_q8, Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d4fc0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Apply(trade_operations::BonusFavor& player) const {
    player.ChangeSendTradeRouteFavorByBonusType(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d4ff0
bool AdjustPlayerSendTradeRouteFavorByBonusType::Remove(trade_operations::BonusFavor& player) const {
    player.ChangeSendTradeRouteFavorByBonusType(bonus, sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d5020
bool AdjustPlayerSendTradeRouteFavorByBonusType::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d5670
bool AdjustPlayerTradeRouteByBonusTypeModifier::Initialize(Int amount_q8, Int bonus_type) {
    amount = amount_q8 >> 8;
    bonus = bonus_type;
    return true;
}

// Linux XP2 RVA 0x23d5730
bool AdjustPlayerTradeRouteByBonusTypeModifier::Apply(Player& player) const {
    player.ChangeSendTradeRouteByBonusTypeModifier(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x23d5760
bool AdjustPlayerTradeRouteByBonusTypeModifier::Remove(Player& player) const {
    player.ChangeSendTradeRouteByBonusTypeModifier(bonus, sub(0, amount));
    return true;
}

// Linux XP2 RVA 0x23d5790
bool AdjustPlayerTradeRouteByBonusTypeModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2be5250
Int Rules::GetFavorCostOfVotes(Int votes) const {
    const auto n = magnitude(votes);
    return mul(mul(economic.AdjustForGameSpeed(5 * 256) >> 8, n), sub(n, 1));
}

// Linux XP2 RVA 0x2be5280
Int Rules::GetMaxVoteswithFavor(Int favor) const {
    if (favor <= 0) return 1;
    const float cost = economic.AdjustForGameSpeed(5 * 256) >> 8;
    return static_cast<Int>((std::sqrt(4.0f * favor / cost + 1.0f) + 1.0f) * 0.5f);
}

namespace {
constexpr std::array target_kinds{
    TargetKind::player, TargetKind::religion, TargetKind::resource,
    TargetKind::promotion_class, TargetKind::district, TargetKind::policy,
    TargetKind::government, TargetKind::project, TargetKind::great_work_object,
    TargetKind::great_person_class, TargetKind::minor_civ_bonus, TargetKind::governor,
    TargetKind::yield, TargetKind::building, TargetKind::feature,
    TargetKind::unit_operation,
};

std::span<const TargetDefinition> catalog(const Manager& manager, TargetKind kind) {
    const auto it = manager.target_definitions.find(kind);
    if (it == manager.target_definitions.end()) return {};
    return it->second;
}

// DefinitionCollectionWithTypeIndex::Find accepts a collection index first,
// then searches by hash. At (used to export options) accepts only indices.
std::optional<Int> target_index(std::span<const TargetDefinition> rows, Hash value) {
    if (value < rows.size()) return static_cast<Int>(value);
    const auto it = std::ranges::find(rows, value, &TargetDefinition::hash);
    if (it == rows.end()) return std::nullopt;
    return static_cast<Int>(it - rows.begin());
}
} // namespace

// Each block lists the matching concrete methods in TargetKind declaration order.
// Linux XP2 RVA 0x2c58550
// Linux XP2 RVA 0x2c58bc0
// Linux XP2 RVA 0x2c592a0
// Linux XP2 RVA 0x2c59970
// Linux XP2 RVA 0x2c5a060
// Linux XP2 RVA 0x2c5a750
// Linux XP2 RVA 0x2c5ae40
// Linux XP2 RVA 0x2c5b530
// Linux XP2 RVA 0x2c5bc20
// Linux XP2 RVA 0x2c5c310
// Linux XP2 RVA 0x2c5ca00
// Linux XP2 RVA 0x2c5d0f0
// Linux XP2 RVA 0x2c5d7e0
// Linux XP2 RVA 0x2c5ded0
// Linux XP2 RVA 0x2c5e5c0
// Linux XP2 RVA 0x2c5ecb0
void ResolutionTarget::FindResolutionOptions(const Manager& manager) {
    const auto& alive = manager.alive_majors;
    for (Int id : alive) {
        auto& options = possible.at(id);
        options.clear();
        if (kind == TargetKind::player) options = alive;
        else if (kind == TargetKind::religion) options = manager.religions;
        else {
            const auto rows = catalog(manager, kind);
            for (std::size_t i = 0; i < rows.size(); ++i) options.push_back(static_cast<Int>(i));
        }
        chosen[id] = -1;
    }
}

// Linux XP2 RVA 0x2c61370
// Linux XP2 RVA 0x2c614c0
// Linux XP2 RVA 0x2c61500
// Linux XP2 RVA 0x2c61540
// Linux XP2 RVA 0x2c61580
// Linux XP2 RVA 0x2c615c0
// Linux XP2 RVA 0x2c61600
// Linux XP2 RVA 0x2c61640
// Linux XP2 RVA 0x2c61680
// Linux XP2 RVA 0x2c616c0
// Linux XP2 RVA 0x2c61700
// Linux XP2 RVA 0x2c61740
// Linux XP2 RVA 0x2c61780
// Linux XP2 RVA 0x2c617c0
// Linux XP2 RVA 0x2c61800
// Linux XP2 RVA 0x2c61840
const std::vector<Int>& ResolutionTarget::GetPossibleResolutionTargetsFor(Int player) const {
    return possible.at(player);
}

// Linux XP2 RVA 0x2c587f0
// Linux XP2 RVA 0x2c58e70
// Linux XP2 RVA 0x2c59580
// Linux XP2 RVA 0x2c59c50
// Linux XP2 RVA 0x2c5a340
// Linux XP2 RVA 0x2c5aa30
// Linux XP2 RVA 0x2c5b120
// Linux XP2 RVA 0x2c5b810
// Linux XP2 RVA 0x2c5bf00
// Linux XP2 RVA 0x2c5c5f0
// Linux XP2 RVA 0x2c5cce0
// Linux XP2 RVA 0x2c5d3d0
// Linux XP2 RVA 0x2c5dac0
// Linux XP2 RVA 0x2c5e1b0
// Linux XP2 RVA 0x2c5e8a0
// Linux XP2 RVA 0x2c5ef90
void ResolutionTarget::GetPossibleResolutionTargetHashesFor(
        const Manager& manager, Int player, std::vector<Hash>& result) const {
    result.clear();
    const auto rows = catalog(manager, kind);
    for (Hash index : possible.at(player)) {
        if (kind == TargetKind::player) result.push_back(index);
        else if (index < rows.size()) result.push_back(rows[index].hash);
    }
}

// Linux XP2 RVA 0x2c58880
// Linux XP2 RVA 0x2c58f10
// Linux XP2 RVA 0x2c59620
// Linux XP2 RVA 0x2c59cf0
// Linux XP2 RVA 0x2c5a3e0
// Linux XP2 RVA 0x2c5aad0
// Linux XP2 RVA 0x2c5b1c0
// Linux XP2 RVA 0x2c5b8b0
// Linux XP2 RVA 0x2c5bfa0
// Linux XP2 RVA 0x2c5c690
// Linux XP2 RVA 0x2c5cd80
// Linux XP2 RVA 0x2c5d470
// Linux XP2 RVA 0x2c5db60
// Linux XP2 RVA 0x2c5e250
// Linux XP2 RVA 0x2c5e940
// Linux XP2 RVA 0x2c5f030
void ResolutionTarget::SetPossibleResolutionTargetsByHashFor(
        const Manager& manager, Int player, std::span<const Hash> hashes) {
    auto& options = possible.at(player);
    options.clear();
    const auto rows = catalog(manager, kind);
    for (Hash hash : hashes) {
        if (kind == TargetKind::player) options.push_back(static_cast<Int>(hash));
        else if (auto index = target_index(rows, hash)) options.push_back(*index);
    }
}

// Linux XP2 RVA 0x2c61080
// Linux XP2 RVA 0x2c61490
// Linux XP2 RVA 0x2c614e0
// Linux XP2 RVA 0x2c61520
// Linux XP2 RVA 0x2c61560
// Linux XP2 RVA 0x2c615a0
// Linux XP2 RVA 0x2c615e0
// Linux XP2 RVA 0x2c61620
// Linux XP2 RVA 0x2c61660
// Linux XP2 RVA 0x2c616a0
// Linux XP2 RVA 0x2c616e0
// Linux XP2 RVA 0x2c61720
// Linux XP2 RVA 0x2c61760
// Linux XP2 RVA 0x2c617a0
// Linux XP2 RVA 0x2c617e0
// Linux XP2 RVA 0x2c61820
void ResolutionTarget::SubmitTarget(Int player, Int index) {
    chosen.at(player) = index;
}

// Linux XP2 RVA 0x2956b10
// Linux XP2 RVA 0x2954890
// Linux XP2 RVA 0x295b110
// Linux XP2 RVA 0x2954dd0
// Linux XP2 RVA 0x2954c10
// Linux XP2 RVA 0x2955850
// Linux XP2 RVA 0x2958310
// Linux XP2 RVA 0x2958e50
// Linux XP2 RVA 0x295af50
// Linux XP2 RVA 0x295b2d0
// Linux XP2 RVA 0x29593d0
// Linux XP2 RVA 0x2954a50
// Linux XP2 RVA 0x2953e90
// Linux XP2 RVA 0x29546d0
// Linux XP2 RVA 0x2958850
Hash GetTargetTypeHash(std::span<const TargetDefinition> rows, Hash value) {
    if (value < rows.size()) return rows[value].hash;
    return IsHash(value) ? value : UINT32_MAX;
}

// Linux XP2 RVA 0x2952290
// Linux XP2 RVA 0x2951890
// Linux XP2 RVA 0x2953890
// Linux XP2 RVA 0x2951a10
// Linux XP2 RVA 0x2951990
// Linux XP2 RVA 0x2951d10
// Linux XP2 RVA 0x2952a90
// Linux XP2 RVA 0x2952e10
// Linux XP2 RVA 0x2953810
// Linux XP2 RVA 0x2953910
// Linux XP2 RVA 0x2953010
// Linux XP2 RVA 0x2951910
// Linux XP2 RVA 0x2951590
// Linux XP2 RVA 0x2951810
// Linux XP2 RVA 0x2952c10
Hash Manager::GetTargetHash(TargetKind kind, Int value) const {
    return GetTargetTypeHash(catalog(*this, kind), static_cast<Hash>(value));
}

// Linux XP2 RVA 0x2c626e0
// Linux XP2 RVA 0x2c61e70
// Linux XP2 RVA 0x2c61e80
// Linux XP2 RVA 0x2c61e90
// Linux XP2 RVA 0x2c61ea0
// Linux XP2 RVA 0x2c61eb0
// Linux XP2 RVA 0x2c61ec0
// Linux XP2 RVA 0x2c61ed0
// Linux XP2 RVA 0x2c61ee0
// Linux XP2 RVA 0x2c61ef0
// Linux XP2 RVA 0x2c61f00
// Linux XP2 RVA 0x2c61f10
// Linux XP2 RVA 0x2c61f20
// Linux XP2 RVA 0x2c61f30
// Linux XP2 RVA 0x2c61f40
// Linux XP2 RVA 0x2c61f50
void ResolutionTarget::SubmitTargetFallback(Int, TargetKind, Hash) {}

// Linux XP2 RVA 0x2c61480
// Linux XP2 RVA 0x2c610a0
// Linux XP2 RVA 0x2c610d0
// Linux XP2 RVA 0x2c61100
// Linux XP2 RVA 0x2c61130
// Linux XP2 RVA 0x2c61160
// Linux XP2 RVA 0x2c61190
// Linux XP2 RVA 0x2c611c0
// Linux XP2 RVA 0x2c611f0
// Linux XP2 RVA 0x2c61220
// Linux XP2 RVA 0x2c61250
// Linux XP2 RVA 0x2c61280
// Linux XP2 RVA 0x2c612b0
// Linux XP2 RVA 0x2c612e0
// Linux XP2 RVA 0x2c61310
// Linux XP2 RVA 0x2c61340
void ResolutionTarget::SubmitTarget(const Manager& manager, Int player, TargetKind requested, Int value) {
    if (kind == requested) return SubmitTarget(player, value);
    const Hash hash = requested == TargetKind::player ? static_cast<Hash>(value)
                                                      : manager.GetTargetHash(requested, value);
    SubmitTargetFallback(player, requested, hash);
}

// Linux XP2 RVA 0x2c626f0
// Linux XP2 RVA 0x2c61f60
// Linux XP2 RVA 0x2c61fe0
// Linux XP2 RVA 0x2c62060
// Linux XP2 RVA 0x2c620e0
// Linux XP2 RVA 0x2c62160
// Linux XP2 RVA 0x2c621e0
// Linux XP2 RVA 0x2c62260
// Linux XP2 RVA 0x2c622e0
// Linux XP2 RVA 0x2c62360
// Linux XP2 RVA 0x2c623e0
// Linux XP2 RVA 0x2c62460
// Linux XP2 RVA 0x2c624e0
// Linux XP2 RVA 0x2c62560
// Linux XP2 RVA 0x2c625e0
// Linux XP2 RVA 0x2c62660
const std::vector<Int>& ResolutionTarget::EmptyTargets(TargetKind requested) const {
    static const std::array<std::vector<Int>, target_kinds.size()> empty{};
    const auto it = std::ranges::find(target_kinds, requested);
    return empty.at(it - target_kinds.begin());
}

// Linux XP2 RVA 0x2c614b0
// Linux XP2 RVA 0x2c61380
// Linux XP2 RVA 0x2c61390
// Linux XP2 RVA 0x2c613a0
// Linux XP2 RVA 0x2c613b0
// Linux XP2 RVA 0x2c613c0
// Linux XP2 RVA 0x2c613d0
// Linux XP2 RVA 0x2c613e0
// Linux XP2 RVA 0x2c613f0
// Linux XP2 RVA 0x2c61400
// Linux XP2 RVA 0x2c61410
// Linux XP2 RVA 0x2c61420
// Linux XP2 RVA 0x2c61430
// Linux XP2 RVA 0x2c61440
// Linux XP2 RVA 0x2c61450
// Linux XP2 RVA 0x2c61460
const std::vector<Int>& ResolutionTarget::GetPossibleResolutionTargetsFor(
        Int player, TargetKind requested) const {
    return kind == requested ? GetPossibleResolutionTargetsFor(player) : EmptyTargets(requested);
}

// Linux XP2 RVA 0x2c587b0
// Linux XP2 RVA 0x2c58e30
// Linux XP2 RVA 0x2c59540
// Linux XP2 RVA 0x2c59c10
// Linux XP2 RVA 0x2c5a300
// Linux XP2 RVA 0x2c5a9f0
// Linux XP2 RVA 0x2c5b0e0
// Linux XP2 RVA 0x2c5b7d0
// Linux XP2 RVA 0x2c5bec0
// Linux XP2 RVA 0x2c5c5b0
// Linux XP2 RVA 0x2c5cca0
// Linux XP2 RVA 0x2c5d390
// Linux XP2 RVA 0x2c5da80
// Linux XP2 RVA 0x2c5e170
// Linux XP2 RVA 0x2c5e860
// Linux XP2 RVA 0x2c5ef50
void ResolutionTarget::SetPlayerChoiceToDefault(Int player) {
    chosen.at(player) = possible.at(player).at(0);
}

// Linux XP2 RVA 0x2c587a0
// Linux XP2 RVA 0x2c58e20
// Linux XP2 RVA 0x2c59530
// Linux XP2 RVA 0x2c59c00
// Linux XP2 RVA 0x2c5a2f0
// Linux XP2 RVA 0x2c5a9e0
// Linux XP2 RVA 0x2c5b0d0
// Linux XP2 RVA 0x2c5b7c0
// Linux XP2 RVA 0x2c5beb0
// Linux XP2 RVA 0x2c5c5a0
// Linux XP2 RVA 0x2c5cc90
// Linux XP2 RVA 0x2c5d380
// Linux XP2 RVA 0x2c5da70
// Linux XP2 RVA 0x2c5e160
// Linux XP2 RVA 0x2c5e850
// Linux XP2 RVA 0x2c5ef40
void ResolutionTarget::SetFinalTarget(Hash index) {
    final_target = static_cast<Int>(index);
}

// Linux XP2 RVA 0x2c61470
// Linux XP2 RVA 0x2c614d0
// Linux XP2 RVA 0x2c61510
// Linux XP2 RVA 0x2c61550
// Linux XP2 RVA 0x2c61590
// Linux XP2 RVA 0x2c615d0
// Linux XP2 RVA 0x2c61610
// Linux XP2 RVA 0x2c61650
// Linux XP2 RVA 0x2c61690
// Linux XP2 RVA 0x2c616d0
// Linux XP2 RVA 0x2c61710
// Linux XP2 RVA 0x2c61750
// Linux XP2 RVA 0x2c61790
// Linux XP2 RVA 0x2c617d0
// Linux XP2 RVA 0x2c61810
// Linux XP2 RVA 0x2c61850
Hash ResolutionTarget::GetFinalTargetIndex() const {
    return static_cast<Hash>(final_target);
}

// Linux XP2 RVA 0x2c58a00
// Linux XP2 RVA 0x2c590c0
// Linux XP2 RVA 0x2c59790
// Linux XP2 RVA 0x2c59e60
// Linux XP2 RVA 0x2c5a550
// Linux XP2 RVA 0x2c5ac40
// Linux XP2 RVA 0x2c5b330
// Linux XP2 RVA 0x2c5ba20
// Linux XP2 RVA 0x2c5c110
// Linux XP2 RVA 0x2c5c800
// Linux XP2 RVA 0x2c5cef0
// Linux XP2 RVA 0x2c5d5e0
// Linux XP2 RVA 0x2c5dcd0
// Linux XP2 RVA 0x2c5e3c0
// Linux XP2 RVA 0x2c5eab0
// Linux XP2 RVA 0x2c5f1a0
Hash ResolutionTarget::GetChosenTargetIndices(const Manager& manager, Slots& result) const {
    result = chosen;
    return kind == TargetKind::player ? 64 : static_cast<Hash>(catalog(manager, kind).size());
}

// Linux XP2 RVA 0x2c58480
// Linux XP2 RVA 0x2c58b20
// Linux XP2 RVA 0x2c591f0
// Linux XP2 RVA 0x2c598c0
// Linux XP2 RVA 0x2c59fb0
// Linux XP2 RVA 0x2c5a6a0
// Linux XP2 RVA 0x2c5ad90
// Linux XP2 RVA 0x2c5b480
// Linux XP2 RVA 0x2c5bb70
// Linux XP2 RVA 0x2c5c260
// Linux XP2 RVA 0x2c5c950
// Linux XP2 RVA 0x2c5d040
// Linux XP2 RVA 0x2c5d730
// Linux XP2 RVA 0x2c5de20
// Linux XP2 RVA 0x2c5e510
// Linux XP2 RVA 0x2c5ec00
const char* ResolutionTarget::GetResolutionTypeString() const {
    switch (kind) {
        case TargetKind::player: return "PlayerType";
        case TargetKind::religion: return "ReligionType";
        case TargetKind::resource: return "ResourceType";
        case TargetKind::promotion_class: return "UnitPromotionClass";
        case TargetKind::district: return "DistrictType";
        case TargetKind::policy: return "PolicyType";
        case TargetKind::government: return "GovernmentType";
        case TargetKind::project: return "ProjectType";
        case TargetKind::great_work_object: return "GreatWorkObjectType";
        case TargetKind::great_person_class: return "GreatPersonClassType";
        case TargetKind::minor_civ_bonus: return "MinorCivBonusType";
        case TargetKind::governor: return "GovernorType";
        case TargetKind::yield: return "YieldType";
        case TargetKind::building: return "BuildingType";
        case TargetKind::feature: return "FeatureType";
        case TargetKind::unit_operation: return "OperationType";
        default: return nullptr;
    }
}

// Linux XP2 RVA 0x2c58490
// Linux XP2 RVA 0x2c58b30
// Linux XP2 RVA 0x2c59200
// Linux XP2 RVA 0x2c598d0
// Linux XP2 RVA 0x2c59fc0
// Linux XP2 RVA 0x2c5a6b0
// Linux XP2 RVA 0x2c5ada0
// Linux XP2 RVA 0x2c5b490
// Linux XP2 RVA 0x2c5bb80
// Linux XP2 RVA 0x2c5c270
// Linux XP2 RVA 0x2c5c960
// Linux XP2 RVA 0x2c5d050
// Linux XP2 RVA 0x2c5d740
// Linux XP2 RVA 0x2c5de30
// Linux XP2 RVA 0x2c5e520
// Linux XP2 RVA 0x2c5ec10
std::string ResolutionTarget::GetTargetTypeString(const Manager& manager) const {
    if (kind == TargetKind::player) return std::to_string(final_target);
    const auto rows = catalog(manager, kind);
    if (auto index = target_index(rows, final_target)) return rows[*index].type;
    return {};
}

// Linux XP2 RVA 0x2c55c90
void Resolution::InitializeTarget(TargetKind kind) {
    if (kind == TargetKind::unspecified) {
        if (type == -1) return;
        kind = definition_kind;
    }
    if (std::ranges::find(target_kinds, kind) != target_kinds.end())
        target = std::make_shared<ResolutionTarget>(kind);
}

// Linux XP2 RVA 0x2c56520
Resolution::Resolution() : type(-1) {
    options.fill(-1);
}

// Linux XP2 RVA 0x2c565d0
Resolution::Resolution(Int id, TargetKind kind) : type(id) {
    options.fill(-1);
    if (type != -1) definition_kind = kind;
    InitializeTarget(definition_kind);
}

// Linux XP2 RVA 0x204bb50
Int Resolution::GetResolutionType() const {
    return type;
}

// Linux XP2 RVA 0x204da20
// Linux XP2 RVA 0x204e880
// Linux XP2 RVA 0x204ee40
// Linux XP2 RVA 0x204f9b0
// Linux XP2 RVA 0x204bb00
// Linux XP2 RVA 0x204df70
// Linux XP2 RVA 0x204c660
// Linux XP2 RVA 0x204e2c0
// Linux XP2 RVA 0x204cf70
// Linux XP2 RVA 0x204c9b0
// Linux XP2 RVA 0x204d530
// Linux XP2 RVA 0x2050560
// Linux XP2 RVA 0x204f400
// Linux XP2 RVA 0x204ffe0
// Linux XP2 RVA 0x204c170
// Linux XP2 RVA 0x2050c90
void Resolution::GetResolutionTargets(Int player, TargetKind kind, std::vector<Int>& result) const {
    if (in_range(player) && target) result = target->GetPossibleResolutionTargetsFor(player, kind);
}

// Linux XP2 RVA 0x204dd40
// Linux XP2 RVA 0x204eb40
// Linux XP2 RVA 0x204f100
// Linux XP2 RVA 0x204fc70
// Linux XP2 RVA 0x204be50
// Linux XP2 RVA 0x204dfc0
// Linux XP2 RVA 0x204c6b0
// Linux XP2 RVA 0x204e580
// Linux XP2 RVA 0x204d230
// Linux XP2 RVA 0x204cc70
// Linux XP2 RVA 0x204d7f0
// Linux XP2 RVA 0x2050820
// Linux XP2 RVA 0x204f6c0
// Linux XP2 RVA 0x2050260
// Linux XP2 RVA 0x204c430
// Linux XP2 RVA 0x2050f50
void Resolution::SubmitTargetAndOption(
        const Manager& manager, Int player, TargetKind kind, Int value, Int option) {
    if (in_range(player)) options[player] = option;
    if (target) target->SubmitTarget(manager, player, kind, value);
}

// Linux XP2 RVA 0x280cdf0
Int Resolution::GetWinningPlayer() const {
    return winner;
}

// Linux XP2 RVA 0x2907860
const char* Resolution::GetResolutionTypeString() const {
    return target ? target->GetResolutionTypeString() : nullptr;
}

// Linux XP2 RVA 0x2c4f950
std::string Resolution::GetTargetTypeString(const Manager& manager) const {
    return target ? target->GetTargetTypeString(manager) : std::string{};
}

// Linux XP2 RVA 0x2c58350
bool Resolution::IsBiddingAllowed(Hash segment) const {
    return segment == Congress::special;
}

// Linux XP2 RVA 0x2c566d0
void Resolution::Copy(const Resolution& other) {
    *this = other;
}

// Linux XP2 RVA 0x2c58360
void Resolution::Reset(bool inactive) {
    votes.fill(inactive ? -1 : 0);
}

// Linux XP2 RVA 0x2c58340
bool Resolution::IsVotingAllowed(Hash segment) const {
    return segment == Congress::regular;
}

// Linux XP2 RVA 0x2c56cf0
Int Resolution::GetPlayerVotes(Int player) const {
    return in_range(player) ? votes[player] : 0;
}

// Linux XP2 RVA 0x2c56d10
bool Resolution::SetPlayerVotes(Int player, Int amount) {
    if (!in_range(player)) return false;
    votes[player] = std::max(amount, 0);
    return true;
}

// Linux XP2 RVA 0x2c56d40
Int Resolution::GetTotalVotes() const {
    Int total = 0;
    for (auto count : votes) total = add(total, count);
    return total;
}

// Linux XP2 RVA 0x280cd40
Int Resolution::GetSelectedOption() const {
    return in_range(winner) ? options[winner] : -1;
}

// Linux XP2 RVA 0x280d040
Int Resolution::GetSelectedOption(Int player) const {
    return in_range(player) ? options[player] : -1;
}

// Linux XP2 RVA 0x2c583c0
bool Resolution::DidPlayerChooseWinningTarget(Int player) const {
    return in_range(player) && target &&
           static_cast<Hash>(target->chosen[player]) == target->GetFinalTargetIndex();
}

namespace {
bool map_luxury(const StockValidation& rules, Hash hash) {
    const auto it = rules.resources.find(hash);
    if (it == rules.resources.end()) return false;
    const auto& r = it->second;
    return r.luxury && (r.frequency > 0 || r.sea_frequency > 0) && r.map_count > 0;
}

bool named(std::string_view type, std::initializer_list<std::string_view> names) {
    return std::ranges::find(names, type) != names.end();
}
} // namespace

// Gameplay filters from the stock expansion's worldcongress.lua. These are
// script handlers, separate from the native CallProcessor boundaries below.
std::vector<Hash> StockValidation::CanUseResolutions(const Manager& manager,
                                                     std::span<const Hash> input) const {
    std::vector<Hash> result;
    for (Hash hash : input) {
        const auto* def = find_definition(manager.definitions, static_cast<Int>(hash));
        if (def && def->type == "WC_RES_WORLD_RELIGION" && manager.religions.empty()) continue;
        if (def && def->type == "WC_RES_DIPLOVICTORY" && !diplomatic_victory) continue;
        if (def && def->type == "WC_RES_LUXURY" &&
            std::ranges::none_of(catalog(manager, TargetKind::resource),
                [&](const auto& row) { return map_luxury(*this, row.hash); })) continue;
        result.push_back(hash);
    }
    return result;
}

std::optional<std::vector<Hash>> StockValidation::Validate(
        const Manager& manager, const ResolutionDefinition& d, Int player,
        const std::vector<Hash>& input) const {
    const auto& name = d.validator;
    std::vector<Hash> result;
    if (named(name, {"WC_Validate_BorderControl", "WC_Validate_MigrationTreaty",
                     "WC_Validate_ArmsControlTreaty", "WC_Validate_TradeTreaty",
                     "WC_Validate_DiploVictory"})) {
        const auto& met = manager.players.at(player).met;
        for (Int id : manager.alive_majors)
            if (met.contains(id) || id == player) result.push_back(static_cast<Hash>(id));
        return result;
    }
    if (name == "WC_Validate_GreatWorkObjects") return input;
    if (name == "WC_Validate_PolicyTreaty") {
        if (unlocked && obsolete)
            for (const auto& row : catalog(manager, TargetKind::policy))
                if (unlocked(player, row.hash) && !obsolete(player, row.hash)) result.push_back(row.hash);
        return result;
    }
    if (name == "WC_Validate_Patronage") {
        if (!available_class) return input;
        Int index = 0;
        for (const auto& row : catalog(manager, TargetKind::great_person_class))
            if (available_class(index++)) result.push_back(row.hash);
        return result;
    }

    // These lists are cached for the script lifetime, even when initially empty.
    if (!cache.contains(name)) {
        auto select = [&](TargetKind kind, auto matches) {
            for (const auto& row : catalog(manager, kind))
                if (matches(row)) result.push_back(row.hash);
        };
        if (name == "WC_Validate_LuxuryBan") {
            select(TargetKind::resource, [&](const auto& r) { return map_luxury(*this, r.hash); });
        } else if (name == "WC_Validate_PowerResourceBan") {
            for (Hash hash : consumption_resources) {
                auto it = resources.find(hash);
                if (it != resources.end() && it->second.power_provided != 0) result.push_back(hash);
            }
        } else if (name == "WC_Validate_YieldBan") {
            select(TargetKind::yield, [](const auto& r) {
                return named(r.type, {"YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_FAITH"});
            });
        } else if (name == "WC_Validate_PowerBuilding") {
            select(TargetKind::building, [](const auto& r) {
                return named(r.type, {"BUILDING_COAL_POWER_PLANT", "BUILDING_FOSSIL_FUEL_POWER_PLANT",
                                      "BUILDING_POWER_PLANT"});
            });
        } else if (name == "WC_ValidateGovernanceDoctrine") {
            select(TargetKind::governor, [&](const auto& r) { return !trait_governors.contains(r.hash); });
        } else if (name == "WC_Validate_WorldIdeology") {
            select(TargetKind::government, [&](const auto& r) { return wildcard_governments.contains(r.hash); });
        } else if (name == "WC_Validate_UrbanDevelopment") {
            select(TargetKind::district, [](const auto& r) {
                return named(r.type, {"DISTRICT_CITY_CENTER", "DISTRICT_HOLY_SITE", "DISTRICT_CAMPUS",
                    "DISTRICT_ENCAMPMENT", "DISTRICT_HARBOR", "DISTRICT_AERODROME",
                    "DISTRICT_COMMERCIAL_HUB", "DISTRICT_ENTERTAINMENT_COMPLEX", "DISTRICT_THEATER",
                    "DISTRICT_INDUSTRIAL_ZONE", "DISTRICT_GOVERNMENT", "DISTRICT_WATER_ENTERTAINMENT_COMPLEX",
                    "DISTRICT_DIPLOMATIC_QUARTER", "DISTRICT_PRESERVE"});
            });
        } else if (name == "WC_Validate_PublicWorks") {
            select(TargetKind::project, [&](const auto& r) {
                return space_projects.contains(r.hash) || wmd_projects.contains(r.hash);
            });
        } else if (name == "WC_Validate_DeforestationFeature") {
            select(TargetKind::feature, [](const auto& r) {
                return named(r.type, {"FEATURE_MARSH", "FEATURE_FOREST", "FEATURE_JUNGLE"});
            });
        } else if (name == "WC_Validate_ESPIONAGE_PACT") {
            select(TargetKind::unit_operation, [&](const auto& r) {
                auto it = offensive_spy_probabilities.find(r.hash);
                return it != offensive_spy_probabilities.end() && it->second > 0;
            });
        } else if (name == "WC_Validate_MILITARY_ADVISORY") {
            select(TargetKind::promotion_class, [](const auto& r) {
                return named(r.type, {"PROMOTION_CLASS_RECON", "PROMOTION_CLASS_MELEE",
                    "PROMOTION_CLASS_RANGED", "PROMOTION_CLASS_ANTI_CAVALRY", "PROMOTION_CLASS_LIGHT_CAVALRY",
                    "PROMOTION_CLASS_HEAVY_CAVALRY", "PROMOTION_CLASS_SIEGE"});
            });
        } else return std::nullopt;
        cache.emplace(name, std::move(result));
    }
    result = cache.at(name);
    if (name == "WC_Validate_UrbanDevelopment") {
        auto future = [&](const auto& eras, Hash hash) {
            auto it = eras.find(hash);
            return it != eras.end() && it->second > manager.chronology;
        };
        std::erase_if(result, [&](Hash hash) {
            return future(district_civic_era, hash) || future(district_tech_era, hash);
        });
    }
    return result;
}

// Linux XP2 RVA 0x2c56970
void Resolution::FindResolutionOptions(const Manager& manager, const ResolutionDefinition& d) {
    if (target) target->FindResolutionOptions(manager);
    if (d.validator.empty()) return;
    for (Int player : manager.alive_majors) {
        if (!target) throw std::logic_error("missing resolution target for validation");
        std::vector<Hash> choices;
        target->GetPossibleResolutionTargetHashesFor(manager, player, choices);
        std::optional<std::vector<Hash>> result;
        if (manager.validate_targets) result = manager.validate_targets(d, player, choices);
        else if (manager.stock_validation)
            result = manager.stock_validation->Validate(manager, d, player, choices);
        if (result) target->SetPossibleResolutionTargetsByHashFor(manager, player, *result);
    }
}

namespace {
struct Option {
    Int total = 0, maximum = 0;
    std::vector<Int> voters;
    std::vector<Int> per_target;

    explicit Option(Hash count) : per_target(count) {}

    Int winning_target(const Resolution& r, const Manager& m, const std::vector<Int>& supporters) {
        maximum = *std::max_element(per_target.begin(), per_target.end());
        if (!maximum) return -1;
        std::vector<Int> tied;
        for (std::size_t i = 0; i < per_target.size(); ++i)
            if (per_target[i] == maximum) tied.push_back(static_cast<Int>(i));
        if (tied.size() == 1) return tied.front();

        std::vector<Int> spent(per_target.size()), balance(per_target.size());
        std::vector<float> fraction(per_target.size());
        for (auto t : tied) {
            for (auto id : supporters) {
                if (r.target->chosen[id] != t) continue;
                spent[t] = add(spent[t], m.rules.GetFavorCostOfVotes(r.votes[id]));
                // Each voter contributes the running target cost plus current favor.
                balance[t] = add(balance[t], add(spent[t], m.players.at(id).favor));
            }
            if (balance[t]) fraction[t] = static_cast<float>(spent[t]) / balance[t];
        }
        const auto best = *std::max_element(fraction.begin(), fraction.end());
        std::erase_if(tied, [&](Int t) {
            if (fraction[t] == best) return false;
            spent[t] = 0;
            return true;
        });
        if (tied.size() > 1) {
            const auto cost = *std::max_element(spent.begin(), spent.end());
            std::erase_if(tied, [&](Int t) { return spent[t] != cost; });
        }
        if (tied.size() > 1) {
            const auto least = *std::min_element(tied.begin(), tied.end(),
                [&](Int a, Int b) { return balance[a] < balance[b]; });
            std::erase_if(tied, [&](Int t) { return balance[t] != balance[least]; });
        }
        return tied.at(0);
    }
};
} // namespace

// Linux XP2 RVA 0x2c56d90
Int Resolution::CalculateWinningPlayer(const Manager& manager) {
    winner = -1;
    if (!target) throw std::logic_error("missing resolution target");
    for (auto id : manager.alive_majors) {
        if (votes.at(id) != 0) continue;
        votes[id] = 1;
        options[id] = 1;
        target->SetPlayerChoiceToDefault(id);
    }
    Slots indices;
    const Hash targets = target->GetChosenTargetIndices(manager, indices);
    if (!targets) throw std::logic_error("empty resolution target collection");
    Option first(targets), second(targets);
    for (Int i = 0; i < 64; ++i) {
        if (options[i] != 1 && options[i] != 2) continue;
        auto& side = options[i] == 1 ? first : second;
        side.voters.push_back(i);
        side.total = add(side.total, votes[i]);
        auto& count = side.per_target.at(indices[i]);
        count = add(count, votes[i]);
    }
    const auto a = first.winning_target(*this, manager, first.voters);
    // Both tie passes use the option-one supporter list at stack offset 0x108.
    const auto b = second.winning_target(*this, manager, first.voters);
    bool choose_first = first.total > second.total;
    if (first.total == second.total) {
        choose_first = first.maximum == second.maximum
            ? first.voters.at(0) < second.voters.at(0) : first.maximum > second.maximum;
    }
    winner = (choose_first ? first : second).voters.at(0);
    target->SetFinalTarget(choose_first ? a : b);
    return winner;
}

// Linux XP2 RVA 0x2c4e2a0
Policy::Policy() = default;

// Linux XP2 RVA 0x2038df0
Int Policy::GetTarget() const { return target; }

// Linux XP2 RVA 0x2c4fee0
Int Policy::GetPolicyType() const { return -1; }

// Linux XP2 RVA 0x2c4fef0
bool Policy::IsVotingAllowed(Hash) const { return false; }

// Linux XP2 RVA 0x2c4e3c0
Discussion::Discussion() = default;

// Linux XP2 RVA 0x2c4e410
Discussion::Discussion(Int subject, Int requesting) : proposer(requesting) {
    target = subject;
}

Discussion::Discussion(Int subject, Int requesting, Int discussion, std::vector<Int> options,
                       Int applied, Int outcome) : Discussion(subject, requesting) {
    type = discussion;
    choices = std::move(options);
    applied_turn = applied;
    passed = outcome;
}

// Linux XP2 RVA 0x2038dc0
Int Discussion::GetDiscussionType() const { return type; }

// Linux XP2 RVA 0x280cec0
Int Discussion::GetRequestingPlayer() const { return proposer; }

// Linux XP2 RVA 0x2c4fed0
Int Discussion::GetPolicyType() const { return 1; }

// Linux XP2 RVA 0x2c4e480
bool Discussion::IsDiscussionAvailable(Int value) const {
    return std::ranges::find(choices, value) != choices.end();
}

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed(Hash segment) const {
    return segment == Congress::regular || segment == Congress::special;
}

// Linux XP2 RVA 0x2c4e310
bool Policy::HasPlayerInteractedWith(Int player, Hash segment) const {
    return !IsVotingAllowed(segment) || (in_range(player) && votes[player] != 0);
}

// Linux XP2 RVA 0x280cf20
Int Policy::GetPlayerVotes(Int player) const {
    return in_range(player) ? votes[player] : 0;
}

// Linux XP2 RVA 0x2c4e380
bool Policy::SetPlayerVotes(Int player, Int amount) {
    if (!in_range(player)) return false;
    votes[player] = amount;
    return true;
}

// Linux XP2 RVA 0x2c4a330
void Manager::Initialize(Congress* world) {
    parent = world;
    if (!parent) return;
    // This single world binding routes player activation and both phase signals.
    EditParent()->manager = this;
    resolutions.clear();
    discussions.clear();
    resolutions_for_injection.clear();
    history.clear();
    for (const auto& def : definitions) history.try_emplace(def.id);
}

// Linux XP2 RVA 0x2c4a520
Congress* Manager::EditParent() { return parent; }

// Linux XP2 RVA 0x2c4a5f0
const Congress* Manager::GetParent() const { return parent; }

// Linux XP2 RVA 0x2c4a590
void Manager::Uninitialize() {
    if (parent && parent->manager == this) parent->manager = nullptr;
}

// Linux XP2 RVA 0x2c4a5c0
void Manager::Reset() {
    auto* world = parent;
    Uninitialize();
    Initialize(world);
}

// Linux XP2 RVA 0x280d0c0
Int Manager::GetLastSpecialCongressTurn() const { return last_special; }

// Linux XP2 RVA 0x2c4adb0
void Manager::OnPlayerTurnStarted(Int player, const Congress& world) {
    const auto announce = [&](Hash event, Hash notification) {
        if (report) report(player, event);
        if (notify) notify(player, notification);
    };
    const bool disabled = world.segments.IsTurnSegmentDisabled(Congress::special);
    const bool reopened = disabled && sub(sub(current_turn, last_special), rules.minimum_special_interval) == 1;
    std::vector<Hash> types, reasons;
    std::vector<Int> targets;
    const bool available = GetDiscussionsToDecideOn(types, targets, reasons, player, world);
    if (!disabled) {
        if (available) announce(0xfdc05d8b, 0x35600c64);
        else if (notify) notify(player, 0x7179594d);
    } else if (available) {
        if (reopened) {
            announce(0x54e4377b, 0xe3fdab07);
        } else {
            for (std::size_t i = 0; i < reasons.size(); ++i) {
                if (reasons[i] != UINT32_MAX) continue;
                const auto* e = DiscussionToEmergency(static_cast<Int>(types[i]), targets[i]);
                if (!e) throw std::logic_error("missing emergency for an available proposal");
                if (add(e->GetStartingTurn(), 1) == current_turn || e->GetStartingTurn() == current_turn)
                    announce(0x54e4377b, 0x363b8805);
            }
        }
    }
    if (segment == Congress::regular) announce(0xdabc2341, 0x3b627e38);
    else if (segment == Congress::special) announce(0x43b572fb, 0x3b627e38);
    else if (segment == Congress::resolution && report) report(player, 0x34b2426d);
}

// Linux XP2 RVA 0x2c4b400
const Emergency* Manager::DiscussionToEmergency(Int type, Int target) const {
    const auto* def = find_definition(discussion_definitions, type);
    if (!def || def->emergency == -1) return nullptr;
    return emergencies.GetEmergency(target, def->emergency);
}

// Linux XP2 RVA 0x2c4ccc0
Emergency* Manager::EditDiscussionToEmergency(const Discussion& d) {
    const auto* def = find_definition(discussion_definitions, d.GetDiscussionType());
    if (!def || def->emergency == -1) return nullptr;
    return emergencies.EditEmergency(d.GetTarget(), def->emergency);
}

// Linux XP2 RVA 0x2c4c250
const Emergency* Manager::DiscussionToEmergency(const Discussion& d) const {
    const auto* def = find_definition(discussion_definitions, d.GetDiscussionType());
    if (!def || def->emergency == -1) return nullptr;
    return emergencies.GetEmergency(d.GetTarget(), def->emergency);
}

// Linux XP2 RVA 0x2c4a900
bool Manager::GetWorldCongressHasDiscussions() const {
    for (const auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (e && !e->expired && e->end == -1 && e->target != -1 && d.passed == -1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c4db40
bool Manager::CanCallSpecialSession(const Congress& world) const {
    return (sub(current_turn, last_special) > rules.minimum_special_interval ||
            current_turn == last_special) && world.era >= world.initial_era;
}

// Linux XP2 RVA 0x2c4e060
Int Manager::GetTurnsUntilNextNormalSession(const Congress& world) const {
    const Int interval = world.SessionInterval();
    if (last_regular == current_turn && last_regular != -1) return 0;
    return std::max(0, sub(interval, last_regular == -1 ? world.elapsed : sub(current_turn, last_regular)));
}

// Linux XP2 RVA 0x2c4e240
bool Manager::IsInSession() const {
    return segment == Congress::regular || segment == Congress::special;
}

// Linux XP2 RVA 0x280cf60
Int Manager::GetLastCongressTurn() const {
    return last_regular;
}

// Linux XP2 RVA 0x2038950
Hash ResolutionDefinition::GetTargetKindHash() const {
    return static_cast<Hash>(kind);
}

// Linux XP2 RVA 0x203c6b0
Int ResolutionDefinition::GetCollectionIndex() const {
    return id;
}

// Linux XP2 RVA 0x20388e0
const ResolutionDefinition* Manager::FindResolutionDefinition(Hash value) const {
    return find_definition(definitions, static_cast<Int>(value));
}

// Linux XP2 RVA 0x295aa70
Int GetResolutionTypeIndex(std::span<const ResolutionDefinition> definitions, Hash value) {
    // Fixtures may supply a subset of the native dense collection. The IDs
    // identify the original slots even when the subset is out of order.
    const auto id = static_cast<Int>(value);
    if (std::ranges::find(definitions, id, &ResolutionDefinition::id) != definitions.end()) return id;
    if (!IsHash(value)) return -1;
    const auto it = std::ranges::find(definitions, value, &ResolutionDefinition::hash);
    return it == definitions.end() ? -1 : it->GetCollectionIndex();
}

// Linux XP2 RVA 0x29536b0
Int Manager::GetResolutionIndex(Int value) const {
    return GetResolutionTypeIndex(definitions, static_cast<Hash>(value));
}

// Linux XP2 RVA 0x2c4df90
const Resolution* Manager::FindResolution(Int type) const {
    const Int id = GetResolutionIndex(type);
    for (const auto& r : resolutions) if (r.GetResolutionType() == id) return &r;
    return nullptr;
}

// Linux XP2 RVA 0x2c4e260
const Resolution* Manager::FindOldResolution(Int type) const {
    const Int id = GetResolutionIndex(type);
    if (id == -1) return nullptr;
    const auto it = history.find(id);
    return it == history.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2c4e000
const char* Manager::GetResolutionTypeString(Int type) const {
    const Int id = GetResolutionIndex(type);
    if (id == -1) return nullptr;
    return Resolution(id, FindResolutionDefinition(id)->kind).GetResolutionTypeString();
}

// Linux XP2 RVA 0x2c4dec0
bool Manager::GetActiveDiscussions(std::vector<const Discussion*>& result) const {
    result.clear();
    if (IsInSession() || segment == Congress::resolution) return false;
    for (const auto& d : discussions) {
        const auto* emergency = DiscussionToEmergency(d);
        if (emergency && emergency->IsActive()) result.push_back(&d);
    }
    return true;
}

// Linux XP2 RVA 0x2c4e0e0
void Manager::GetItemsFromLastSession(std::vector<const Discussion*>& items,
                                      std::vector<Int>& types) const {
    items.clear();
    types.clear();
    if (last_regular == last_special) return;
    const auto turn = std::max(last_regular, last_special);
    if (turn == -1) return;
    if (turn == last_regular)
        for (const auto& r : resolutions) types.push_back(r.GetResolutionType());
    for (const auto& d : discussions) if (d.applied_turn >= turn) items.push_back(&d);
}

// Linux XP2 RVA 0x2c4e360
bool Policy::IsNew(Int turn) const {
    return applied_turn == sub(turn, 1);
}

// Linux XP2 RVA 0x2c4d370
bool Manager::GetResolutionsToDecideOn(std::vector<Int>& result, Int player) const {
    result.clear();
    if (segment != Congress::resolution) return false;
    for (const auto& r : resolutions) if (r.winner == player) result.push_back(r.type);
    return true;
}

// Linux XP2 RVA 0x2c4d420
bool Manager::GetResolutionsToVoteOn(std::vector<Int>& result, Int) const {
    result.clear();
    if (segment != Congress::regular) return false;
    for (const auto& r : resolutions) result.push_back(r.type);
    return true;
}

// Linux XP2 RVA 0x2c4d4c0
bool Manager::GetActiveResolutions(std::vector<Int>& result) const {
    result.clear();
    if (IsInSession() || segment == Congress::resolution) return false;
    for (const auto& r : resolutions) result.push_back(r.type);
    return true;
}

// The vote, target query and two decision searches use the same predicate.
// Linux XP2 RVA 0x2c4e840
// Linux XP2 RVA 0x204da50
// Linux XP2 RVA 0x204e8b0
// Linux XP2 RVA 0x204ee70
// Linux XP2 RVA 0x204f9e0
// Linux XP2 RVA 0x204bb30
// Linux XP2 RVA 0x204dfa0
// Linux XP2 RVA 0x204c690
// Linux XP2 RVA 0x204e2f0
// Linux XP2 RVA 0x204cfa0
// Linux XP2 RVA 0x204c9e0
// Linux XP2 RVA 0x204d560
// Linux XP2 RVA 0x2050590
// Linux XP2 RVA 0x204f430
// Linux XP2 RVA 0x2050010
// Linux XP2 RVA 0x204c1a0
// Linux XP2 RVA 0x2050cc0
// Linux XP2 RVA 0x204dda0
// Linux XP2 RVA 0x204eba0
// Linux XP2 RVA 0x204f160
// Linux XP2 RVA 0x204fcd0
// Linux XP2 RVA 0x204beb0
// Linux XP2 RVA 0x204e020
// Linux XP2 RVA 0x204c710
// Linux XP2 RVA 0x204e5e0
// Linux XP2 RVA 0x204d290
// Linux XP2 RVA 0x204ccd0
// Linux XP2 RVA 0x204d850
// Linux XP2 RVA 0x2050880
// Linux XP2 RVA 0x204f720
// Linux XP2 RVA 0x20502c0
// Linux XP2 RVA 0x204c490
// Linux XP2 RVA 0x2050fb0
// Linux XP2 RVA 0x2051420
// Linux XP2 RVA 0x2051480
// Linux XP2 RVA 0x20514b0
// Linux XP2 RVA 0x20514e0
// Linux XP2 RVA 0x2051510
// Linux XP2 RVA 0x2051540
// Linux XP2 RVA 0x2051570
// Linux XP2 RVA 0x20515a0
// Linux XP2 RVA 0x20515d0
// Linux XP2 RVA 0x2051600
// Linux XP2 RVA 0x2051630
// Linux XP2 RVA 0x2051690
// Linux XP2 RVA 0x2051660
// Linux XP2 RVA 0x2051450
// Linux XP2 RVA 0x20516c0
// Linux XP2 RVA 0x2050fe0
bool Resolution::MatchesType(Int index) const {
    return GetResolutionType() == index;
}

namespace {
auto ballot_entry(auto& manager, Int resolution) {
    const auto id = manager.GetResolutionIndex(resolution);
    return std::ranges::find_if(manager.resolutions, [id](const Resolution& r) { return r.MatchesType(id); });
}
} // namespace

// Linux XP2 RVA 0x204d870
// Linux XP2 RVA 0x204e630
// Linux XP2 RVA 0x204ebf0
// Linux XP2 RVA 0x204f770
// Linux XP2 RVA 0x204b880
// Linux XP2 RVA 0x204ddc0
// Linux XP2 RVA 0x204c4b0
// Linux XP2 RVA 0x204e070
// Linux XP2 RVA 0x204cd20
// Linux XP2 RVA 0x204c760
// Linux XP2 RVA 0x204d2e0
// Linux XP2 RVA 0x2050310
// Linux XP2 RVA 0x204f1b0
// Linux XP2 RVA 0x204fe50
// Linux XP2 RVA 0x204bf20
// Linux XP2 RVA 0x20508d0
void Manager::GetPossibleResolutionTargets(
        Int player, Int resolution, TargetKind kind, std::vector<Int>& result) const {
    const auto r = ballot_entry(*this, resolution);
    if (r != resolutions.end()) r->GetResolutionTargets(player, kind, result);
}

// Linux XP2 RVA 0x204d940
// Linux XP2 RVA 0x204e700
// Linux XP2 RVA 0x204ecc0
// Linux XP2 RVA 0x204f840
// Linux XP2 RVA 0x204b950
// Linux XP2 RVA 0x204de90
// Linux XP2 RVA 0x204c580
// Linux XP2 RVA 0x204e140
// Linux XP2 RVA 0x204cdf0
// Linux XP2 RVA 0x204c830
// Linux XP2 RVA 0x204d3b0
// Linux XP2 RVA 0x20503e0
// Linux XP2 RVA 0x204f280
// Linux XP2 RVA 0x204fef0
// Linux XP2 RVA 0x204bff0
// Linux XP2 RVA 0x20509a0
bool Manager::SubmitResolutionDecision(Int player, Int resolution, TargetKind kind, Int value, Int option) {
    const auto r = ballot_entry(*this, resolution);
    if (r == resolutions.end()) return false;
    // UnitPromotionClassTypes is unsigned. The other 15 overloads test the sign bit.
    if (kind != TargetKind::promotion_class && value < 0) return false;
    r->SubmitTargetAndOption(*this, player, kind, value, option);
    return true;
}

// Linux XP2 RVA 0x2038f50
// Linux XP2 RVA 0x2039230
// Linux XP2 RVA 0x20393a0
// Linux XP2 RVA 0x2039510
// Linux XP2 RVA 0x2039670
// Linux XP2 RVA 0x20397e0
// Linux XP2 RVA 0x2039950
// Linux XP2 RVA 0x2039ac0
// Linux XP2 RVA 0x2039c30
// Linux XP2 RVA 0x2039da0
// Linux XP2 RVA 0x2039f10
// Linux XP2 RVA 0x203a1f0
// Linux XP2 RVA 0x203a080
// Linux XP2 RVA 0x20390c0
// Linux XP2 RVA 0x203a360
// Linux XP2 RVA 0x2050a90
bool Manager::SubmitResolutionDecisionFromUi(
        Int player, Int resolution, TargetKind kind, Int selection, Int option) {
    const auto r = ballot_entry(*this, resolution);
    if (r == resolutions.end() || (kind != TargetKind::promotion_class && selection < 0)) return false;
    std::vector<Int> choices;
    r->GetResolutionTargets(player, kind, choices);
    if (static_cast<Hash>(selection) >= choices.size()) return false;
    r->SubmitTargetAndOption(*this, player, kind, choices[selection], option);
    return true;
}

// Linux XP2 RVA 0x2c4d010
bool Manager::SubmitResolutionVotes(Int player, Int resolution, Int requested) {
    const auto r = ballot_entry(*this, resolution);
    if (r == resolutions.end() || !has_player_manager || !players.contains(player)) return false;
    auto& p = players.at(player);
    const Int count = std::min<Hash>(rules.GetMaxVoteswithFavor(p.favor), magnitude(requested));
    if (!r->IsVotingAllowed(segment) || !r->SetPlayerVotes(player, requested < 0 ? -count : count))
        return false;
    p.ChangeDiplomaticFavor(sub(0, rules.GetFavorCostOfVotes(count)), 1);
    return true;
}

// Linux XP2 RVA 0x2c4d2f0
Policy* Manager::EditPolicy(const Policy& policy) {
    if (policy.GetPolicyType() != 1) return nullptr;
    for (auto& item : discussions) if (&item == &policy) return &item;
    return nullptr;
}

// Linux XP2 RVA 0x2c4d1b0
bool Manager::SubmitVotes(Int player, const Policy& policy, Int requested) {
    auto* d = EditPolicy(policy);
    if (!d || !has_player_manager || !players.contains(player)) return false;
    auto& p = players.at(player);
    const Int count = std::min(rules.GetMaxVoteswithFavor(p.favor), magnitude(requested));
    if (!d->IsVotingAllowed(segment) || !d->SetPlayerVotes(player, requested < 0 ? sub(0, count) : count))
        return false;
    p.ChangeDiplomaticFavor(sub(0, rules.GetFavorCostOfVotes(count)), 2);
    return true;
}

// Linux XP2 RVA 0x2c4da20
bool Manager::SubmitDiscussionDecision(Int player, Int target, Int discussion, const Congress& world) {
    if (!CanCallSpecialSession(world)) return false;
    const auto* d = find_definition(discussion_definitions, discussion);
    if (!d) return false;
    auto& p = players.at(player);
    auto& proposal = discussions.emplace_back(target, player);
    proposal.type = d->id;
    proposal.choices.push_back(d->id);
    p.ChangeDiplomaticFavor(sub(0, std::min(p.favor, rules.emergency_cost)), 2);
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(Int player, Int target) const {
    for (const auto& d : discussions) if (d.GetRequestingPlayer() == player && d.GetTarget() == target) return &d;
    return nullptr;
}

// Linux XP2 RVA 0x2c4d880
void Manager::FilterDiscussionOptions() {
    // XP2 looks up each definition but unconditionally appends the original
    // value, including duplicate and unresolved choices.
    for (auto& d : discussions) {
        auto original = std::move(d.choices);
        d.choices.clear();
        d.choices.reserve(original.size());
        for (const auto value : original) {
            if (value >= std::ssize(discussion_definitions))
                (void)find_definition(discussion_definitions, value);
            else if (value >= 0)
                (void)discussion_definitions[value];
            d.choices.push_back(value);
        }
    }
}

// Linux XP2 RVA 0x2c4d6e0
void Manager::FindDiscussionOptions(Int player, Int target, std::vector<Hash>& result) const {
    for (const auto& d : discussion_definitions) {
        if (d.emergency == -1) continue;
        if (!emergency_manager) throw std::invalid_argument("missing emergency manager");
        auto* e = emergency_manager->congress.emergencies.EditEmergency(target, d.emergency);
        if (!e) continue;
        // Searching the available choices can close an emergency before the
        // membership test, even when the session interval prevents proposing.
        if (e->end == -1 && emergency_manager->ConfirmEmergency(e, false) != -1) {
            e->complete = true;
            e->end = e->start;
            continue;
        }
        if (!e->ContainsPlayerID(player) || e->GetTarget() == -1 || e->end != -1) continue;
        const auto hostile = emergency_manager->definitions.at(d.emergency).hostile;
        if (hostile && *hostile == (player != target)) result.push_back(d.hash);
    }
}

// Linux XP2 RVA 0x2c4b1c0
bool Manager::GetDiscussionsToDecideOn(std::vector<Hash>& types, std::vector<Int>& targets,
                                        std::vector<Hash>& reasons, Int player, const Congress& world) const {
    const bool allowed = CanCallSpecialSession(world);
    if (segment == Congress::regular || segment == Congress::special) return false;
    if (discussion_definitions.empty()) return false;
    bool available = false;
    for (const auto target : alive_majors) {
        if (!players.at(target).met.contains(player) && target != player) continue;
        std::vector<Hash> options;
        FindDiscussionOptions(player, target, options);
        for (const auto type : options) {
            const auto* existing = FindDiscussion(player, target);
            types.push_back(type);
            targets.push_back(target);
            if (!allowed) reasons.push_back(0x4adc9496);
            else if (existing) reasons.push_back(0xbfae978c);
            else {
                reasons.push_back(UINT32_MAX);
                available = true;
            }
        }
    }
    return available;
}

// Linux XP2 RVA 0x2c4dc20
bool Manager::GetDiscussionsToVoteOn(std::vector<const Discussion*>& result,
                                     std::vector<Hash>& reasons, Int player) const {
    result.clear(); // The original only clears the discussion vector.
    if (!IsInSession()) return false;
    for (const auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (!e || e->expired || e->end != -1) continue;
        Hash reason = 0x16032d43u;
        if (segment == Congress::regular) {
            if (e->target != -1) continue;
        } else {
            if (e->target == -1 || !e->hostile) continue;
            if (!players.at(player).met.contains(e->target) && player != e->target)
                reason = 0x132c85afu;
            else if (*e->hostile && player == e->target)
                reason = 0xe828215bu;
            else if (std::ranges::find(e->members, player) == e->members.end())
                reason = 0x3b9d34a2u;
            else if (!*e->hostile && player == e->target)
                reason = 0x40aeebb6u;
        }
        result.push_back(&d);
        reasons.push_back(reason);
    }
    return true;
}

// Linux XP2 RVA 0x2c4f3e0
Int RemoveAtRandom(std::vector<Int>& pool, Random& gameplay) {
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto value = pool.at(index);
    pool.erase(pool.begin() + index);
    return value;
}

// Linux XP2 RVA 0x2c4c2c0
void Manager::FindDiscussionInjections(Random& gameplay) {
    Discussion d;
    for (const auto& def : discussion_definitions) {
        if (def.emergency == -1) continue;
        const auto* e = emergencies.GetEmergency(-1, def.emergency);
        if (e && e->target == -1 && e->end == -1)
            d.choices.push_back(static_cast<Int>(def.hash));
    }
    if (!d.choices.empty()) {
        auto pool = d.choices;
        d.type = RemoveAtRandom(pool, gameplay);
        discussions.push_back(std::move(d));
    }
}

// Linux XP2 RVA 0x2c4c480
void Manager::FindResolutionOptions() {
    for (auto& r : resolutions) {
        const auto* d = find_definition(definitions, r.type);
        if (!d) throw std::logic_error("missing resolution definition");
        r.FindResolutionOptions(*this, *d);
    }
}

// Linux XP2 RVA 0x2c4b460
void Manager::OnNewPhaseStarted(Int previous, Random& gameplay) {
    if (!has_player_manager) return;
    if (segment == Congress::regular) {
        last_regular = current_turn;
        emit(*this, Signal::regular_start);
        std::set<Int> prior;
        for (const auto& r : resolutions) {
            prior.insert(r.type);
            history[r.type].Copy(r);
        }
        resolutions.clear();

        std::vector<Hash> candidates;
        for (const auto& d : definitions) {
            if (d.earliest && *d.earliest > chronology) continue;
            if (d.latest && *d.latest < chronology) continue;
            candidates.push_back(d.hash);
        }
        // The engine starts with all bits set. Only a successful processor call
        // replaces that mask with the returned hashes, even for an empty result.
        std::optional<std::vector<Hash>> allowed;
        if (validate_resolutions) allowed = validate_resolutions(candidates);
        else if (stock_validation) allowed = stock_validation->CanUseResolutions(*this, candidates);
        std::set<Int> admitted;
        if (allowed) {
            for (Hash key : *allowed)
                if (const auto* d = find_definition(definitions, static_cast<Int>(key)))
                    admitted.insert(d->id);
        }
        std::vector<Int> pool, injections;
        for (const auto& d : definitions) {
            if (allowed && !admitted.contains(d.id)) continue;
            (d.injection ? injections : pool).push_back(d.id);
        }
        const auto count = std::min<std::size_t>(2, pool.size());
        const auto draws = std::min(count + 1, pool.size());
        std::vector<Int> drawn;
        for (std::size_t i = 0; i < draws; ++i) drawn.push_back(RemoveAtRandom(pool, gameplay));
        auto append = [&](Int type) {
            const auto* d = find_definition(definitions, type);
            if (!d) throw std::logic_error("missing resolution definition");
            resolutions.emplace_back(type, d->kind).Reset(false);
        };
        for (std::size_t i = 0; i < draws && resolutions.size() < count; ++i) {
            if (i == 0 && draws > count && prior.contains(drawn[i])) continue;
            append(drawn[i]);
        }
        if (!injections.empty()) append(RemoveAtRandom(injections, gameplay));

        auto old = std::move(discussions);
        discussions.clear();
        for (auto& d : old) {
            const auto* e = DiscussionToEmergency(d);
            if (e && !e->expired && !e->complete && e->target != -1 && d.passed != 0)
                discussions.push_back(std::move(d));
        }
        FindDiscussionInjections(gameplay);
        FindResolutionOptions();
        StoreFavorEnteringCongress();
        emit(*this, Signal::regular_ready);
    } else if (segment == Congress::special) {
        last_special = current_turn;
        emit(*this, Signal::special_start);
        emit(*this, Signal::special_event);
        auto old = std::move(discussions);
        discussions.clear();
        for (auto& d : old) {
            const auto same = [&](const Discussion& saved) {
                return saved.target == d.target && saved.type == d.type;
            };
            if (std::ranges::none_of(discussions, same)) discussions.push_back(std::move(d));
        }
        for (const auto& d : discussions) {
            const auto* e = DiscussionToEmergency(d);
            if (!e || e->end != -1 || e->expired) continue;
            if (emergency_manager) emergency_manager->PrepareEmergencyForCongress(e->target, e->type);
            else if (prepare_emergency) prepare_emergency(e->target, e->type);
        }
        StoreFavorEnteringCongress();
        emit(*this, Signal::special_ready);
    } else if (static_cast<Hash>(previous) == Congress::regular ||
               static_cast<Hash>(previous) == Congress::special) {
        emit(*this, Signal::closed);
        for (auto id : alive_majors) emit(*this, Signal::notify_results, id);
    }
}

// Linux XP2 RVA 0x2c4cbd0
void Manager::GetDiscussionsToApplyThisTurn(std::vector<Discussion*>& result) {
    result.clear();
    for (auto& d : discussions) {
        const auto* e = DiscussionToEmergency(d);
        if (e && !e->expired && e->end == -1) result.push_back(&d);
    }
}

// Linux XP2 RVA 0x2c4cd30
void Manager::ApplyDiscussion(Discussion& d) {
    d.applied_turn = current_turn;
    Int total = 0, member_support = 0;
    for (auto n : d.votes) total = add(total, n);
    const auto* found = DiscussionToEmergency(d);
    if (found) {
        for (auto id : found->members) member_support = add(member_support, std::max(0, d.votes.at(id)));
    }
    d.passed = total > 0 && member_support != 0;
    auto* instance = EditDiscussionToEmergency(d);
    if (!instance) return;
    auto& e = *instance;
    if (d.passed) {
        for (Int i = 0; i < 64; ++i) {
            if (d.votes[i] > 0) continue;
            if (emergency_manager) emergency_manager->RejectEmergency(i, d.target, e.type);
            else if (reject_emergency) reject_emergency(i, d.target, e.type);
        }
        if (e.adjusted_duration) {
            e.start = current_turn;
            e.end = add(add(current_turn, *e.adjusted_duration), 1);
        }
    } else {
        e.complete = true;
        e.end = e.start;
    }
}

// Linux XP2 RVA 0x2c4cf40
void Manager::RefundVotes(const Discussion& d) {
    for (Int id : alive_majors) {
        const auto count = d.GetPlayerVotes(id);
        if (d.passed ? count > 0 : count < 0) continue;
        players.at(id).ChangeDiplomaticFavor(rules.GetFavorCostOfVotes(count), 9);
    }
}

// Linux XP2 RVA 0x2c4c9b0
void Manager::RefundVotes(const Resolution& r) {
    for (Int id : alive_majors) {
        auto& p = players.at(id);
        auto cost = [&] { return rules.GetFavorCostOfVotes(r.GetPlayerVotes(id)); };
        if (r.GetSelectedOption(id) != r.GetSelectedOption()) {
            p.ChangeDiplomaticFavor(cost(), 9);
        } else if (!r.DidPlayerChooseWinningTarget(id)) {
            p.ChangeDiplomaticFavor(cost() / 2, 9);
        } else {
            const Int percent = p.GetResolutionEffectRefundPercent(r.type, r.GetSelectedOption());
            if (percent) p.ChangeDiplomaticFavor(mul(cost(), percent) / 100, 9);
            if (change_victory_points) change_victory_points(p, 1);
            else if (p.statistics)
                p.statistics->ChangeDiplomaticVictoryPointsBasedOnTooltip("LOC_DVP_TOOLTIP_AGREEING_RESOLUTIONS", 1);
            else p.victory_points_q8 = add(p.victory_points_q8, 256);
        }
    }
}

// Linux XP2 RVA 0x2c4ad50
void Manager::RemoveEffects() {
    emit(*this, Signal::remove_effects);
    if (destroy_congress_object) destroy_congress_object();
}

// Linux XP2 RVA 0x2c4c750
void Manager::ApplyResolution(const Resolution& r) {
    const auto* def = find_definition(definitions, r.type);
    if (!def) throw std::logic_error("missing resolution definition");
    const auto* key = r.GetResolutionTypeString();
    const auto value = r.GetTargetTypeString(*this);
    for (const auto& effect : def->effects) {
        if (r.GetSelectedOption() == effect.option && attach_modifier)
            attach_modifier(effect.modifier, key, value, true);
    }
}

// Linux XP2 RVA 0x2c4c4d0
void Manager::OnPhaseEnded() {
    if (!IsInSession()) return;
    if (segment == Congress::regular) {
        RemoveEffects();
        for (auto& r : resolutions) r.CalculateWinningPlayer(*this);
        for (auto& r : resolutions) {
            emit(*this, Signal::resolved, r.type);
            emit(*this, Signal::apply_resolution, r.type);
            ApplyResolution(r);
            RefundVotes(r);
        }
    }
    std::vector<Discussion*> pending;
    GetDiscussionsToApplyThisTurn(pending);
    for (auto* d : pending) {
        if (segment == Congress::regular) {
            const auto* e = DiscussionToEmergency(*d);
            if (!e || e->target != -1) continue;
            for (Int id : e->members) if (d->votes.at(id) == 0) d->votes[id] = -1;
        }
        ApplyDiscussion(*d);
        RefundVotes(*d);
    }
}

} // namespace c6::congress

#if 0 // XP2 scaffold
// GameCore::Congress::Discussion
// XP2 pending 0x2c4f560
c6::congress::Discussion::Discussion(const GameCore::Congress::Discussion &) {
    throw "TODO: reconstruct 0x2c4f560";
}
// XP2 pending 0x2c4f630
c6::congress::Discussion::~Discussion() {
    throw "TODO: reconstruct 0x2c4f630";
}
// XP2 pending 0x2c50970
c6::congress::Discussion::Discussion(GameCore::Congress::Discussion &&) {
    throw "TODO: reconstruct 0x2c50970";
}
// XP2 pending 0x2c4e4d0
void c6::congress::Discussion::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    throw "TODO: reconstruct 0x2c4e4d0";
}
// XP2 pending 0x2c4fec0
void c6::congress::Discussion::LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) {
    throw "TODO: reconstruct 0x2c4fec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Manager
// XP2 pending 0x2c49cc0
const GameCore::Congress::Manager & c6::congress::Manager::Get() {
    throw "TODO: reconstruct 0x2c49cc0";
}
// XP2 pending 0x2c49d80
GameCore::Congress::Manager * c6::congress::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2c49d80";
}
// XP2 pending 0x2c49df0
c6::congress::Manager::Manager() {
    throw "TODO: reconstruct 0x2c49df0";
}
// XP2 pending 0x2c4a260
c6::congress::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c4a260";
}
// XP2 pending 0x2c4a310
c6::congress::Manager::~Manager() {
    throw "TODO: reconstruct 0x2c4a310";
}
// XP2 pending 0x2c4d580
void c6::congress::Manager::GetPossibleResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c4d580";
}
// XP2 pending 0x2c4d630
void c6::congress::Manager::GetPossibleResolutionTargetsForUI<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c4d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Policy
// XP2 pending 0x2c4ff30
c6::congress::Policy::Policy(const GameCore::Congress::Policy &) {
    throw "TODO: reconstruct 0x2c4ff30";
}
// XP2 pending 0x2c50a50
c6::congress::Policy::Policy(GameCore::Congress::Policy &&) {
    throw "TODO: reconstruct 0x2c50a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Resolution
// XP2 pending 0x2c4f4c0
c6::congress::Resolution::~Resolution() {
    throw "TODO: reconstruct 0x2c4f4c0";
}
// XP2 pending 0x2c50470
c6::congress::Resolution::Resolution(const GameCore::Congress::Resolution &) {
    throw "TODO: reconstruct 0x2c50470";
}
// XP2 pending 0x2c50530
c6::congress::Resolution::Resolution(GameCore::Congress::Resolution &&) {
    throw "TODO: reconstruct 0x2c50530";
}
// XP2 pending 0x2c50ec0
GameCore::Congress::Resolution & c6::congress::Resolution::operator=(const GameCore::Congress::Resolution &) {
    throw "TODO: reconstruct 0x2c50ec0";
}
// XP2 pending 0x2c542a0
GameCore::Congress::Resolution & c6::congress::Resolution::operator=(GameCore::Congress::Resolution &&) {
    throw "TODO: reconstruct 0x2c542a0";
}
// XP2 pending 0x2c56780
void c6::congress::Resolution::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    throw "TODO: reconstruct 0x2c56780";
}
// XP2 pending 0x2c56820
void c6::congress::Resolution::LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    throw "TODO: reconstruct 0x2c56820";
}
// XP2 pending 0x2c568c0
void c6::congress::Resolution::LogOptionsChosen(GameCore::PlayerTypes player, int option, int target) {
    throw "TODO: reconstruct 0x2c568c0";
}
// XP2 pending 0x280cdc0
String::Basic c6::congress::Resolution::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x280cdc0";
}
// XP2 pending 0x2c58440
void c6::congress::Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c58440";
}
// XP2 pending 0x2c58460
void c6::congress::Resolution::GetChosenTargetsForUI(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c58460";
}
// XP2 pending 0x2c58420
void c6::congress::Resolution::GetResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes player, c6::congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> > & output) const {
    throw "TODO: reconstruct 0x2c58420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionBuildingTarget
// XP2 pending 0x2c5f560
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f560";
}
// XP2 pending 0x2c63aa0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63aa0";
}
// XP2 pending 0x2c5de80
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5de80";
}
// XP2 pending 0x2c5dfe0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5dfe0";
}
// XP2 pending 0x2c5e0a0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5e0a0";
}
// XP2 pending 0x2c5e310
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5e310";
}
// XP2 pending 0x2c5e430
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5e430";
}
// XP2 pending 0x2c5e490
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5e490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionDistrictTarget
// XP2 pending 0x2c5f3b0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f3b0";
}
// XP2 pending 0x2c62f60
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c62f60";
}
// XP2 pending 0x2c5a010
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5a010";
}
// XP2 pending 0x2c5a170
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5a170";
}
// XP2 pending 0x2c5a230
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5a230";
}
// XP2 pending 0x2c5a4a0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5a4a0";
}
// XP2 pending 0x2c5a5c0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5a5c0";
}
// XP2 pending 0x2c5a620
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5a620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionFeatureTarget
// XP2 pending 0x2c5f590
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f590";
}
// XP2 pending 0x2c63be0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63be0";
}
// XP2 pending 0x2c5e570
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5e570";
}
// XP2 pending 0x2c5e6d0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5e6d0";
}
// XP2 pending 0x2c5e790
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5e790";
}
// XP2 pending 0x2c5ea00
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5ea00";
}
// XP2 pending 0x2c5eb20
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5eb20";
}
// XP2 pending 0x2c5eb80
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernmentTarget
// XP2 pending 0x2c5f410
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f410";
}
// XP2 pending 0x2c631e0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c631e0";
}
// XP2 pending 0x2c5adf0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5adf0";
}
// XP2 pending 0x2c5af50
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5af50";
}
// XP2 pending 0x2c5b010
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5b010";
}
// XP2 pending 0x2c5b280
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5b280";
}
// XP2 pending 0x2c5b3a0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5b3a0";
}
// XP2 pending 0x2c5b400
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5b400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernorTarget
// XP2 pending 0x2c5f500
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f500";
}
// XP2 pending 0x2c63820
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63820";
}
// XP2 pending 0x2c5d0a0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5d0a0";
}
// XP2 pending 0x2c5d200
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5d200";
}
// XP2 pending 0x2c5d2c0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5d2c0";
}
// XP2 pending 0x2c5d530
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5d530";
}
// XP2 pending 0x2c5d650
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5d650";
}
// XP2 pending 0x2c5d6b0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5d6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatPersonClassTarget
// XP2 pending 0x2c5f4a0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f4a0";
}
// XP2 pending 0x2c635a0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c635a0";
}
// XP2 pending 0x2c5c2c0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5c2c0";
}
// XP2 pending 0x2c5c420
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5c420";
}
// XP2 pending 0x2c5c4e0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5c4e0";
}
// XP2 pending 0x2c5c750
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5c750";
}
// XP2 pending 0x2c5c870
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5c870";
}
// XP2 pending 0x2c5c8d0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatWorkObjectTarget
// XP2 pending 0x2c5f470
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f470";
}
// XP2 pending 0x2c63460
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63460";
}
// XP2 pending 0x2c5bbd0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5bbd0";
}
// XP2 pending 0x2c5bd30
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5bd30";
}
// XP2 pending 0x2c5bdf0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5bdf0";
}
// XP2 pending 0x2c5c060
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5c060";
}
// XP2 pending 0x2c5c180
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5c180";
}
// XP2 pending 0x2c5c1e0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5c1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionMinorCivBonusTarget
// XP2 pending 0x2c5f4d0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f4d0";
}
// XP2 pending 0x2c636e0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c636e0";
}
// XP2 pending 0x2c5c9b0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5c9b0";
}
// XP2 pending 0x2c5cb10
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5cb10";
}
// XP2 pending 0x2c5cbd0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5cbd0";
}
// XP2 pending 0x2c5ce40
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5ce40";
}
// XP2 pending 0x2c5cf60
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5cf60";
}
// XP2 pending 0x2c5cfc0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5cfc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPlayerTarget
// XP2 pending 0x2c5f2f0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f2f0";
}
// XP2 pending 0x2c62a60
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c62a60";
}
// XP2 pending 0x2c584f0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c584f0";
}
// XP2 pending 0x2c58620
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c58620";
}
// XP2 pending 0x2c586e0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c586e0";
}
// XP2 pending 0x2c58910
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c58910";
}
// XP2 pending 0x2c58a60
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c58a60";
}
// XP2 pending 0x2c58ac0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c58ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPolicyTarget
// XP2 pending 0x2c5f3e0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f3e0";
}
// XP2 pending 0x2c630a0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c630a0";
}
// XP2 pending 0x2c5a700
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5a700";
}
// XP2 pending 0x2c5a860
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5a860";
}
// XP2 pending 0x2c5a920
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5a920";
}
// XP2 pending 0x2c5ab90
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5ab90";
}
// XP2 pending 0x2c5acb0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5acb0";
}
// XP2 pending 0x2c5ad10
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5ad10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionProjectTarget
// XP2 pending 0x2c5f440
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f440";
}
// XP2 pending 0x2c63320
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63320";
}
// XP2 pending 0x2c5b4e0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5b4e0";
}
// XP2 pending 0x2c5b640
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5b640";
}
// XP2 pending 0x2c5b700
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5b700";
}
// XP2 pending 0x2c5b970
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5b970";
}
// XP2 pending 0x2c5ba90
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5ba90";
}
// XP2 pending 0x2c5baf0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5baf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionReligionTarget
// XP2 pending 0x2c5f320
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f320";
}
// XP2 pending 0x2c62ba0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c62ba0";
}
// XP2 pending 0x2c58b80
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c58b80";
}
// XP2 pending 0x2c58ca0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c58ca0";
}
// XP2 pending 0x2c58d60
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c58d60";
}
// XP2 pending 0x2c58fd0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c58fd0";
}
// XP2 pending 0x2c59130
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c59130";
}
// XP2 pending 0x2c59190
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c59190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionResourceTarget
// XP2 pending 0x2c5f350
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f350";
}
// XP2 pending 0x2c62ce0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c62ce0";
}
// XP2 pending 0x2c59250
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c59250";
}
// XP2 pending 0x2c593b0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c593b0";
}
// XP2 pending 0x2c59470
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c59470";
}
// XP2 pending 0x2c596e0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c596e0";
}
// XP2 pending 0x2c59800
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c59800";
}
// XP2 pending 0x2c59860
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c59860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionTarget
// XP2 pending 0x2c61860
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c61860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitOperationTarget
// XP2 pending 0x2c5f5c0
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f5c0";
}
// XP2 pending 0x2c63d20
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63d20";
}
// XP2 pending 0x2c5ec60
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5ec60";
}
// XP2 pending 0x2c5edc0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5edc0";
}
// XP2 pending 0x2c5ee80
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5ee80";
}
// XP2 pending 0x2c5f0f0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5f0f0";
}
// XP2 pending 0x2c5f210
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5f210";
}
// XP2 pending 0x2c5f270
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitPromotionTarget
// XP2 pending 0x2c5f380
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f380";
}
// XP2 pending 0x2c62e20
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c62e20";
}
// XP2 pending 0x2c59920
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c59920";
}
// XP2 pending 0x2c59a80
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c59a80";
}
// XP2 pending 0x2c59b40
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c59b40";
}
// XP2 pending 0x2c59db0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c59db0";
}
// XP2 pending 0x2c59ed0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c59ed0";
}
// XP2 pending 0x2c59f30
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c59f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionYieldTarget
// XP2 pending 0x2c5f530
c6::congress::ResolutionTarget::ResolutionTarget() {
    throw "TODO: reconstruct 0x2c5f530";
}
// XP2 pending 0x2c63960
c6::congress::ResolutionTarget::~ResolutionTarget() {
    throw "TODO: reconstruct 0x2c63960";
}
// XP2 pending 0x2c5d790
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    throw "TODO: reconstruct 0x2c5d790";
}
// XP2 pending 0x2c5d8f0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5d8f0";
}
// XP2 pending 0x2c5d9b0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    throw "TODO: reconstruct 0x2c5d9b0";
}
// XP2 pending 0x2c5dc20
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    throw "TODO: reconstruct 0x2c5dc20";
}
// XP2 pending 0x2c5dd40
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    throw "TODO: reconstruct 0x2c5dd40";
}
// XP2 pending 0x2c5dda0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    throw "TODO: reconstruct 0x2c5dda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>
// XP2 pending 0x22472f0
c6::congress::Manager::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22472f0";
}
// XP2 pending 0x2248230
c6::congress::Manager::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2248230";
}
// XP2 pending 0x22a4420
void c6::congress::Manager::clear() {
    throw "TODO: reconstruct 0x22a4420";
}
// XP2 pending 0x22fc170
void c6::congress::Manager::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22fc170";
}
// XP2 pending 0x22fc1b0
void c6::congress::Manager::push_back(GameCore::Definition::Resolution * value) {
    throw "TODO: reconstruct 0x22fc1b0";
}
// XP2 pending 0x231dcd0
c6::congress::Manager::iterator c6::congress::Manager::begin() {
    throw "TODO: reconstruct 0x231dcd0";
}
// XP2 pending 0x203d630
c6::congress::Manager::const_iterator c6::congress::Manager::begin() const {
    throw "TODO: reconstruct 0x203d630";
}
// XP2 pending 0x231dce0
c6::congress::Manager::iterator c6::congress::Manager::end() {
    throw "TODO: reconstruct 0x231dce0";
}
// XP2 pending 0x203d640
c6::congress::Manager::const_iterator c6::congress::Manager::end() const {
    throw "TODO: reconstruct 0x203d640";
}
// XP2 pending 0x2036950
const GameCore::Definition::Resolution * c6::congress::Manager::At(uint32_t index) const {
    throw "TODO: reconstruct 0x2036950";
}
// XP2 pending 0x210e3d0
const GameCore::Definition::Resolution * c6::congress::Manager::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x210e3d0";
}
// XP2 pending 0x2052700
uint32_t c6::congress::Manager::size() const {
    throw "TODO: reconstruct 0x2052700";
}
// XP2 pending 0x203a8e0
uint32_t c6::congress::Manager::GetCount() const {
    throw "TODO: reconstruct 0x203a8e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resolution
// XP2 pending 0x226b060
c6::congress::ResolutionDefinition::ResolutionDefinition() {
    throw "TODO: reconstruct 0x226b060";
}
// XP2 pending 0x227f9e0
c6::congress::ResolutionDefinition::~ResolutionDefinition() {
    throw "TODO: reconstruct 0x227f9e0";
}
// XP2 pending 0x227fa80
c6::congress::ResolutionDefinition::~ResolutionDefinition() {
    throw "TODO: reconstruct 0x227fa80";
}
// XP2 pending 0x210e420
int32 c6::congress::ResolutionDefinition::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x210e420";
}
// XP2 pending 0x226b1e0
void c6::congress::ResolutionDefinition::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x226b1e0";
}
// XP2 pending 0x22fc1a0
void c6::congress::ResolutionDefinition::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22fc1a0";
}
// XP2 pending 0x203c670
uint32 c6::congress::ResolutionDefinition::GetTypeHash() const {
    throw "TODO: reconstruct 0x203c670";
}
// XP2 pending 0x231dd20
const char * c6::congress::ResolutionDefinition::GetTypeName() const {
    throw "TODO: reconstruct 0x231dd20";
}
// XP2 pending 0x2214980
void c6::congress::ResolutionDefinition::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    throw "TODO: reconstruct 0x2214980";
}
// XP2 pending 0x2037af0
uint32 c6::congress::ResolutionDefinition::GetAITargetChooserHash() const {
    throw "TODO: reconstruct 0x2037af0";
}
// XP2 pending 0x22149e0
void c6::congress::ResolutionDefinition::SetAITargetChooser(const char * aITargetChooser) {
    throw "TODO: reconstruct 0x22149e0";
}
// XP2 pending 0x2c4f1e0
const char * c6::congress::ResolutionDefinition::GetEarliestEra() const {
    throw "TODO: reconstruct 0x2c4f1e0";
}
// XP2 pending 0x2c4f210
uint32 c6::congress::ResolutionDefinition::GetEarliestEraHash() const {
    throw "TODO: reconstruct 0x2c4f210";
}
// XP2 pending 0x2214a60
void c6::congress::ResolutionDefinition::SetEarliestEra(const char * earliestEra) {
    throw "TODO: reconstruct 0x2214a60";
}
// XP2 pending 0x280cd60
const char * c6::congress::ResolutionDefinition::GetEffect1Description() const {
    throw "TODO: reconstruct 0x280cd60";
}
// XP2 pending 0x2214ae0
void c6::congress::ResolutionDefinition::SetEffect1Description(const char * effect1Description) {
    throw "TODO: reconstruct 0x2214ae0";
}
// XP2 pending 0x280cd90
const char * c6::congress::ResolutionDefinition::GetEffect2Description() const {
    throw "TODO: reconstruct 0x280cd90";
}
// XP2 pending 0x2214b40
void c6::congress::ResolutionDefinition::SetEffect2Description(const char * effect2Description) {
    throw "TODO: reconstruct 0x2214b40";
}
// XP2 pending 0x2c4f380
bool c6::congress::ResolutionDefinition::IsInjectionOnly() const {
    throw "TODO: reconstruct 0x2c4f380";
}
// XP2 pending 0x226b1f0
void c6::congress::ResolutionDefinition::SetIsInjectionOnly(bool injectionOnly) {
    throw "TODO: reconstruct 0x226b1f0";
}
// XP2 pending 0x2c4f220
const char * c6::congress::ResolutionDefinition::GetLatestEra() const {
    throw "TODO: reconstruct 0x2c4f220";
}
// XP2 pending 0x2c4f250
uint32 c6::congress::ResolutionDefinition::GetLatestEraHash() const {
    throw "TODO: reconstruct 0x2c4f250";
}
// XP2 pending 0x2214bb0
void c6::congress::ResolutionDefinition::SetLatestEra(const char * latestEra) {
    throw "TODO: reconstruct 0x2214bb0";
}
// XP2 pending 0x295e110
const char * c6::congress::ResolutionDefinition::GetName() const {
    throw "TODO: reconstruct 0x295e110";
}
// XP2 pending 0x2214c30
void c6::congress::ResolutionDefinition::SetName(const char * name) {
    throw "TODO: reconstruct 0x2214c30";
}
// XP2 pending 0x2104310
const char * c6::congress::ResolutionDefinition::GetResolutionType() const {
    throw "TODO: reconstruct 0x2104310";
}
// XP2 pending 0x280cd30
uint32 c6::congress::ResolutionDefinition::GetResolutionTypeHash() const {
    throw "TODO: reconstruct 0x280cd30";
}
// XP2 pending 0x2214c50
void c6::congress::ResolutionDefinition::SetResolutionType(const char * resolutionType) {
    throw "TODO: reconstruct 0x2214c50";
}
// XP2 pending 0x2214c90
void c6::congress::ResolutionDefinition::SetTargetKind(const char * targetKind) {
    throw "TODO: reconstruct 0x2214c90";
}
// XP2 pending 0x2c5f5f0
const char * c6::congress::ResolutionDefinition::GetValidationLua() const {
    throw "TODO: reconstruct 0x2c5f5f0";
}
// XP2 pending 0x2214cd0
void c6::congress::ResolutionDefinition::SetValidationLua(const char * validationLua) {
    throw "TODO: reconstruct 0x2214cd0";
}
// XP2 pending 0x231f4e0
void c6::congress::ResolutionDefinition::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    throw "TODO: reconstruct 0x231f4e0";
}
// XP2 pending 0x242c460
const GameCore::Definition::ResolutionEffectReferenceCollection & c6::congress::ResolutionDefinition::GetEffects() const {
    throw "TODO: reconstruct 0x242c460";
}
// XP2 pending 0x231f7d0
void c6::congress::ResolutionDefinition::SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    throw "TODO: reconstruct 0x231f7d0";
}
// XP2 pending 0x231dcf0
void c6::congress::ResolutionDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231dcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Instance
// XP2 pending 0x2938d80
c6::congress::Emergency::Emergency() {
    throw "TODO: reconstruct 0x2938d80";
}
// XP2 pending 0x2938ee0
c6::congress::Emergency::~Emergency() {
    throw "TODO: reconstruct 0x2938ee0";
}
// XP2 pending 0x2939c50
GameCore::Emergency::Instance & c6::congress::Emergency::operator=(const GameCore::Emergency::Instance &) {
    throw "TODO: reconstruct 0x2939c50";
}
// XP2 pending 0x2939f20
c6::congress::Emergency::Emergency(const GameCore::Emergency::Instance &) {
    throw "TODO: reconstruct 0x2939f20";
}
// XP2 pending 0x21d5ab0
Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator c6::congress::Emergency::begin() const {
    throw "TODO: reconstruct 0x21d5ab0";
}
// XP2 pending 0x21d5ac0
Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator c6::congress::Emergency::end() const {
    throw "TODO: reconstruct 0x21d5ac0";
}
// XP2 pending 0x272ece0
uint c6::congress::Emergency::GetNumGoals() const {
    throw "TODO: reconstruct 0x272ece0";
}
// XP2 pending 0x272ecf0
bool c6::congress::Emergency::GetStatus(uint uIndex) const {
    throw "TODO: reconstruct 0x272ecf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Congress
// XP2 pending 0x2a65990
const GameCore::Player::Congress & c6::congress::Player::Get(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2a65990";
}
// XP2 pending 0x2a659c0
const GameCore::Player::Congress & c6::congress::Player::Get(const GameCore::Player::IInstance * pkPlayer) {
    throw "TODO: reconstruct 0x2a659c0";
}
// XP2 pending 0x2a659e0
const GameCore::Player::Congress & c6::congress::Player::Get(const GameCore::Player::IInstance & kPlayer) {
    throw "TODO: reconstruct 0x2a659e0";
}
// XP2 pending 0x2a65a00
GameCore::Player::Congress & c6::congress::Player::Edit(GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x2a65a00";
}
// XP2 pending 0x2a65a30
GameCore::Player::Congress & c6::congress::Player::Edit(GameCore::Player::IInstance * pkPlayer) {
    throw "TODO: reconstruct 0x2a65a30";
}
// XP2 pending 0x2a65a50
GameCore::Player::Congress & c6::congress::Player::Edit(GameCore::Player::IInstance & kPlayer) {
    throw "TODO: reconstruct 0x2a65a50";
}
// XP2 pending 0x2a65a70
void c6::congress::Player::Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2a65a70";
}
// XP2 pending 0x2a65ae0
GameCore::Player::Congress * c6::congress::Player::Create() {
    throw "TODO: reconstruct 0x2a65ae0";
}
// XP2 pending 0x2a65b50
c6::congress::Player::Player() {
    throw "TODO: reconstruct 0x2a65b50";
}
// XP2 pending 0x2a66320
c6::congress::Player::~Player() {
    throw "TODO: reconstruct 0x2a66320";
}
// XP2 pending 0x2a66430
c6::congress::Player::~Player() {
    throw "TODO: reconstruct 0x2a66430";
}
// XP2 pending 0x2a66f70
AutoVariableString c6::congress::Player::toString() const {
    throw "TODO: reconstruct 0x2a66f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>
// XP2 pending 0x2c4f370
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedVector() {
    throw "TODO: reconstruct 0x2c4f370";
}
// XP2 pending 0x2c4f680
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::~WeightedVector() {
    throw "TODO: reconstruct 0x2c4f680";
}
// XP2 pending 0x2c4f390
unsigned int GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::push_back(const GameCore::ResolutionTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x2c4f390";
}
// XP2 pending 0x2c4f3d0
int GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::size() const {
    throw "TODO: reconstruct 0x2c4f3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement
// XP2 pending 0x2c547a0
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x2c547a0";
}
// XP2 pending 0x2c54920
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2c54920";
}
#endif // XP2 scaffold
