#include "c6/weighted/utilities_weighted_vector.hpp"
#include "c6/congress/congress.hpp"

#include "c6/civics/civics.hpp"
#include "c6/climate/climate.hpp"
#include "c6/congress/congress_effects.hpp"
#include "c6/emergency/emergency.hpp"
#include "c6/influence/envoy_orders.hpp"
#include "c6/pillage.hpp"
#include "c6/policies/policies.hpp"
#include "c6/diplomacy/relations.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/stats/stats.hpp"
#include "c6/trade/trade.hpp"
#include "c6/trade_operations/trade_operations.hpp"
#include "c6/components/world_turn.hpp"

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

void PlayerBinding::InitializePlayer(Int owner) {
    state = &session.players[owner];
    state->id = owner;
}

// Linux XP2 RVA 0x2a65a70
void Player::Register(components::PlayerManager& manager, const char* name, components::Factory factory) {
    manager.congress_index = manager.RegisterComponent(name, std::move(factory));
}

// Linux XP2 RVA 0x2a65990
const Player* Player::Get(const components::PlayerManager& manager, Int id) {
    return Get(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a659c0
const Player* Player::Get(const components::PlayerManager& manager, const components::PlayerComponents* owner) {
    const auto* slot = dynamic_cast<const PlayerBinding*>(owner->GetComponentByIndex(manager.congress_index));
    return slot ? slot->state : nullptr;
}

// Linux XP2 RVA 0x2a659e0
const Player* Player::Get(const components::PlayerManager& manager, const components::PlayerComponents& owner) {
    const auto* slot = dynamic_cast<const PlayerBinding*>(owner.GetComponentByIndex(manager.congress_index));
    return slot ? slot->state : nullptr;
}

// Linux XP2 RVA 0x2a65a50
Player* Player::Edit(components::PlayerManager& manager, components::PlayerComponents& owner) {
    auto* slot = dynamic_cast<PlayerBinding*>(owner.EditComponentByIndex(manager.congress_index));
    return slot ? slot->state : nullptr;
}

// Linux XP2 RVA 0x2a65a00
Player* Player::Edit(components::PlayerManager& manager, Int id) {
    return Edit(manager, manager.roster.at(id));
}

// Linux XP2 RVA 0x2a65a30
Player* Player::Edit(components::PlayerManager& manager, components::PlayerComponents* owner) {
    auto* slot = dynamic_cast<PlayerBinding*>(owner->EditComponentByIndex(manager.congress_index));
    return slot ? slot->state : nullptr;
}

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

// Linux XP2 RVA 0x2c50470
Resolution::Resolution(const Resolution&) = default;

// Linux XP2 RVA 0x2c50530
Resolution::Resolution(Resolution&&) noexcept = default;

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
    if (!d.validator) return std::nullopt;
    const auto& name = *d.validator;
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
    if (!d.GetValidationLua()) return;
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

// Linux XP2 RVA 0x2c4f560
Discussion::Discussion(const Discussion&) = default;

// Linux XP2 RVA 0x2c50970
Discussion::Discussion(Discussion&&) noexcept = default;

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

// Linux XP2 RVA 0x2938d80
Emergency::Emergency() = default;

// Linux XP2 RVA 0x2939f20
Emergency::Emergency(const Emergency&) = default;

Emergency::Emergency(Int target, Int type, Int start, Int end, bool complete, bool expired,
                     std::vector<Int> members, std::optional<Int> duration)
    : target(target), type(type), start(start), end(end), complete(complete), expired(expired),
      members(std::move(members)), adjusted_duration(duration) {}

// Linux XP2 RVA 0x272ece0
Hash Emergency::GetNumGoals() const { return static_cast<Hash>(goals.size()); }

// Linux XP2 RVA 0x2c49df0
Manager::Manager() = default;

// Linux XP2 RVA 0x2c49cc0
const Manager* Manager::Get(const components::Game& game) {
    const auto* slot = dynamic_cast<const components::CongressComponent*>(game.GetComponentByIndex(game.congress_index));
    return slot ? &slot->manager : nullptr;
}

// Linux XP2 RVA 0x2036950
const ResolutionDefinition* Manager::At(Hash index) const {
    return index < size() ? &definitions[index] : nullptr;
}

// Linux XP2 RVA 0x2052700
Hash Manager::size() const { return static_cast<Hash>(definitions.size()); }

// Linux XP2 RVA 0x203a8e0
Hash Manager::GetCount() const { return size(); }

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
    for (Hash i = 0; i < GetCount(); ++i) history.try_emplace(At(i)->GetCollectionIndex());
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

// Linux XP2 RVA 0x203c670
Hash ResolutionDefinition::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x231dd20
const char* ResolutionDefinition::GetTypeName() const { return type.c_str(); }

// Linux XP2 RVA 0x2104310
const char* ResolutionDefinition::GetResolutionType() const { return type.c_str(); }

// Linux XP2 RVA 0x2c4f1e0
const char* ResolutionDefinition::GetEarliestEra() const {
    return earliest_name ? earliest_name->c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f210
Hash ResolutionDefinition::GetEarliestEraHash() const { return earliest_hash; }

// Linux XP2 RVA 0x2c4f220
const char* ResolutionDefinition::GetLatestEra() const {
    return latest_name ? latest_name->c_str() : nullptr;
}

// Linux XP2 RVA 0x2c4f250
Hash ResolutionDefinition::GetLatestEraHash() const { return latest_hash; }

// Linux XP2 RVA 0x2c4f380
bool ResolutionDefinition::IsInjectionOnly() const { return injection; }

// Linux XP2 RVA 0x2c5f5f0
const char* ResolutionDefinition::GetValidationLua() const {
    return validator ? validator->c_str() : nullptr;
}

// Linux XP2 RVA 0x242c460
const std::vector<ResolutionEffect>& ResolutionDefinition::GetEffects() const { return effects; }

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
    return weighted::WeightedVector<Int, 1>::RemoveAtRandom(pool, gameplay);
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
            candidates.push_back(d.GetTypeHash());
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
            (d.IsInjectionOnly() ? injections : pool).push_back(d.id);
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
    for (const auto& effect : def->GetEffects()) {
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

namespace c6::congress {

// XP2 pending 0x2c4e4d0
void Discussion::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c4e4d0: push   rbp
    0x2c4e4d1: push   r15
    0x2c4e4d3: push   r14
    0x2c4e4d5: push   r13
    0x2c4e4d7: push   r12
    0x2c4e4d9: push   rbx
    0x2c4e4da: push   rax
    0x2c4e4db: mov    r14d,ecx
    0x2c4e4de: mov    r15d,edx
    0x2c4e4e1: mov    rbx,rsi
    0x2c4e4e4: mov    rbp,rdi
    0x2c4e4e7: test   rbx,rbx
    0x2c4e4ea: je     2c4e557
    0x2c4e4ec: mov    rax,QWORD PTR [rbx]
    0x2c4e4ef: mov    rdi,rbx
    0x2c4e4f2: call   QWORD PTR [rax+0x38]
    0x2c4e4f5: test   al,al
    0x2c4e4f7: je     2c4e557
    0x2c4e4f9: mov    rax,QWORD PTR [rbx]
    0x2c4e4fc: mov    r13,QWORD PTR [rax+0x10]
    0x2c4e500: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c4e505: mov    rdi,rax
    0x2c4e508: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c4e50d: mov    r12d,eax
    0x2c4e510: call   1f7a0b0 <GameCore::Definitions::GetDiscussionDefinitions()@plt>
    0x2c4e515: mov    esi,DWORD PTR [rbp+0x130]
    0x2c4e51b: mov    rdi,rax
    0x2c4e51e: call   1f5d950 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Discussion>::Find(unsigned int) const@plt>
    0x2c4e523: mov    rdi,rax
    0x2c4e526: call   1f51de0 <GameCore::Definition::Discussion::GetDiscussionType() const@plt>
    0x2c4e52b: mov    rcx,rax
    0x2c4e52e: lea    rsi,[rip+0x3257e2]        # 2f73d17 <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x1f7>
    0x2c4e535: xor    eax,eax
    0x2c4e537: mov    rdi,rbx
    0x2c4e53a: mov    edx,r12d
    0x2c4e53d: mov    r8d,r15d
    0x2c4e540: mov    r9d,r14d
    0x2c4e543: mov    r11,r13
    0x2c4e546: add    rsp,0x8
    0x2c4e54a: pop    rbx
    0x2c4e54b: pop    r12
    0x2c4e54d: pop    r13
    0x2c4e54f: pop    r14
    0x2c4e551: pop    r15
    0x2c4e553: pop    rbp
    0x2c4e554: jmp    r11
    0x2c4e557: add    rsp,0x8
    0x2c4e55b: pop    rbx
    0x2c4e55c: pop    r12
    0x2c4e55e: pop    r13
    0x2c4e560: pop    r14
    0x2c4e562: pop    r15
    0x2c4e564: pop    rbp
    0x2c4e565: ret
    */
    ::xp2::unimplemented(0x2c4e4d0);
}

// XP2 pending 0x2c4f630
void Discussion::Destruct() {
    /* XP2 assembly
    0x2c4f630: mov    rax,QWORD PTR [rip+0xec8321]        # 3b17958 <vtable for GameCore::Congress::Discussion+0x302c0>
    0x2c4f637: add    rax,0x10
    0x2c4f63b: mov    QWORD PTR [rdi],rax
    0x2c4f63e: add    rdi,0x118
    0x2c4f645: jmp    1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2c4f630);
}

// XP2 pending 0x2c4fec0
void Discussion::LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) {
    /* XP2 assembly
    0x2c4fec0: ret
    */
    ::xp2::unimplemented(0x2c4fec0);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x2c49d80
GameCore::Congress::Manager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2c49d80: push   rbp
    0x2c49d81: push   r14
    0x2c49d83: push   rbx
    0x2c49d84: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2c49d89: mov    ebp,eax
    0x2c49d8b: lea    rdx,[rip+0x329df9]        # 2f73b8b <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x6b>
    0x2c49d92: mov    edi,0x3f8
    0x2c49d97: mov    ecx,0xcd
    0x2c49d9c: mov    r8d,0x33
    0x2c49da2: xor    r9d,r9d
    0x2c49da5: mov    esi,ebp
    0x2c49da7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2c49dac: mov    rbx,rax
    0x2c49daf: mov    rdi,rbx
    0x2c49db2: call   1e9cd70 <GameCore::Congress::Manager::Manager()@plt>
    0x2c49db7: mov    rax,rbx
    0x2c49dba: pop    rbx
    0x2c49dbb: pop    r14
    0x2c49dbd: pop    rbp
    0x2c49dbe: ret
    0x2c49dbf: mov    r14,rax
    0x2c49dc2: lea    rdx,[rip+0x329dc2]        # 2f73b8b <typeinfo name for GameCore::Congress::Manager::Initialize(GameCore::Game::IInstance*)::$_2+0x6b>
    0x2c49dc9: mov    ecx,0xcd
    0x2c49dce: mov    r8d,0x33
    0x2c49dd4: xor    r9d,r9d
    0x2c49dd7: mov    rdi,rbx
    0x2c49dda: mov    esi,ebp
    0x2c49ddc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2c49de1: mov    rdi,r14
    0x2c49de4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c49d80);
}

// XP2 pending 0x2c4a260
// XP2 pending 0x2c4a310
void Manager::Destruct() {
    /* XP2 assembly
    0x2c4a260: push   rbx
    0x2c4a261: mov    rbx,rdi
    0x2c4a264: mov    rax,QWORD PTR [rip+0xecd2b5]        # 3b17520 <vtable for GameCore::Congress::Manager+0x2ff30>
    0x2c4a26b: add    rax,0x10
    0x2c4a26f: mov    QWORD PTR [rbx],rax
    0x2c4a272: lea    rdi,[rbx+0x3e8]
    0x2c4a279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a27e: lea    rdi,[rbx+0x3d8]
    0x2c4a285: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a28a: lea    rdi,[rbx+0x3c8]
    0x2c4a291: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c4a296: lea    rdi,[rbx+0x188]
    0x2c4a29d: call   1ed4f20 <FAutoVariable<GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2a2: lea    rdi,[rbx+0x160]
    0x2c4a2a9: call   1ef4b00 <FAutoVariable<Types::Vector<GameCore::Congress::Discussion, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ae: lea    rdi,[rbx+0x138]
    0x2c4a2b5: call   1e6c3c0 <FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ba: lea    rdi,[rbx+0x110]
    0x2c4a2c1: call   1e6c3c0 <FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2c6: lea    rdi,[rbx+0xf8]
    0x2c4a2cd: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2d2: lea    rdi,[rbx+0xe0]
    0x2c4a2d9: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2de: lea    rdi,[rbx+0xc8]
    0x2c4a2e5: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2ea: lea    rdi,[rbx+0xb0]
    0x2c4a2f1: call   1f5ae30 <FAutoVariable<int, GameCore::Congress::Manager>::~FAutoVariable()@plt>
    0x2c4a2f6: lea    rdi,[rbx+0x18]
    0x2c4a2fa: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2c4a2ff: mov    rdi,rbx
    0x2c4a302: pop    rbx
    0x2c4a303: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2c4a310: push   rbx
    0x2c4a311: mov    rbx,rdi
    0x2c4a314: call   1e69f40 <GameCore::Congress::Manager::~Manager()@plt>
    0x2c4a319: mov    rdi,rbx
    0x2c4a31c: pop    rbx
    0x2c4a31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2c4a260);
}

// XP2 pending 0x2c4d580
void Manager::GetPossibleResolutionTargets(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, ::xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c4d580: push   rbp
    0x2c4d581: push   r15
    0x2c4d583: push   r14
    0x2c4d585: push   r13
    0x2c4d587: push   r12
    0x2c4d589: push   rbx
    0x2c4d58a: push   rax
    0x2c4d58b: mov    r14,rcx
    0x2c4d58e: mov    r15d,esi
    0x2c4d591: mov    r12,rdi
    0x2c4d594: mov    edi,edx
    0x2c4d596: call   1f00a60 <GameCore::Types::GetIndex(GameCore::ResolutionTypes)@plt>
    0x2c4d59b: mov    r13d,eax
    0x2c4d59e: add    r12,0x120
    0x2c4d5a5: mov    rdi,r12
    0x2c4d5a8: call   1f526f0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c4d5ad: mov    rbp,rax
    0x2c4d5b0: mov    rdi,r12
    0x2c4d5b3: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d5b8: mov    rbx,rax
    0x2c4d5bb: mov    DWORD PTR [rsp],r13d
    0x2c4d5bf: cmp    rbp,rbx
    0x2c4d5c2: je     2c4d5eb
    0x2c4d5c4: mov    r13,rsp
    0x2c4d5c7: nop    WORD PTR [rax+rax*1+0x0]
    0x2c4d5d0: mov    rdi,r13
    0x2c4d5d3: mov    rsi,rbp
    0x2c4d5d6: call   2c4e860 <GameCore::Congress::Manager::GetPossibleResolutionTargets<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const::$_4::operator()(GameCore::Congress::Resolution const&) const>
    0x2c4d5db: test   al,al
    0x2c4d5dd: jne    2c4d5eb
    0x2c4d5df: add    rbp,0x218
    0x2c4d5e6: cmp    rbx,rbp
    0x2c4d5e9: jne    2c4d5d0
    0x2c4d5eb: mov    rdi,r12
    0x2c4d5ee: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d5f3: test   rbp,rbp
    0x2c4d5f6: je     2c4d619
    0x2c4d5f8: cmp    rbp,rax
    0x2c4d5fb: je     2c4d619
    0x2c4d5fd: mov    rdi,rbp
    0x2c4d600: mov    esi,r15d
    0x2c4d603: mov    rdx,r14
    0x2c4d606: add    rsp,0x8
    0x2c4d60a: pop    rbx
    0x2c4d60b: pop    r12
    0x2c4d60d: pop    r13
    0x2c4d60f: pop    r14
    0x2c4d611: pop    r15
    0x2c4d613: pop    rbp
    0x2c4d614: jmp    1e97990 <void GameCore::Congress::Resolution::GetResolutionTargets<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2c4d619: add    rsp,0x8
    0x2c4d61d: pop    rbx
    0x2c4d61e: pop    r12
    0x2c4d620: pop    r13
    0x2c4d622: pop    r14
    0x2c4d624: pop    r15
    0x2c4d626: pop    rbp
    0x2c4d627: ret
    */
    ::xp2::unimplemented(0x2c4d580);
}

// XP2 pending 0x2c4d630
void Manager::GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, ::xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, ::xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c4d630: push   rbp
    0x2c4d631: push   r15
    0x2c4d633: push   r14
    0x2c4d635: push   r13
    0x2c4d637: push   r12
    0x2c4d639: push   rbx
    0x2c4d63a: push   rax
    0x2c4d63b: mov    r14,rcx
    0x2c4d63e: mov    r15d,esi
    0x2c4d641: mov    r12,rdi
    0x2c4d644: mov    edi,edx
    0x2c4d646: call   1f00a60 <GameCore::Types::GetIndex(GameCore::ResolutionTypes)@plt>
    0x2c4d64b: mov    r13d,eax
    0x2c4d64e: add    r12,0x120
    0x2c4d655: mov    rdi,r12
    0x2c4d658: call   1f526f0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c4d65d: mov    rbp,rax
    0x2c4d660: mov    rdi,r12
    0x2c4d663: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d668: mov    rbx,rax
    0x2c4d66b: mov    DWORD PTR [rsp],r13d
    0x2c4d66f: cmp    rbp,rbx
    0x2c4d672: je     2c4d69b
    0x2c4d674: mov    r13,rsp
    0x2c4d677: nop    WORD PTR [rax+rax*1+0x0]
    0x2c4d680: mov    rdi,r13
    0x2c4d683: mov    rsi,rbp
    0x2c4d686: call   2c4e880 <GameCore::Congress::Manager::GetPossibleResolutionTargetsForUI<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const::$_5::operator()(GameCore::Congress::Resolution const&) const>
    0x2c4d68b: test   al,al
    0x2c4d68d: jne    2c4d69b
    0x2c4d68f: add    rbp,0x218
    0x2c4d696: cmp    rbx,rbp
    0x2c4d699: jne    2c4d680
    0x2c4d69b: mov    rdi,r12
    0x2c4d69e: call   1ebeed0 <Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c4d6a3: test   rbp,rbp
    0x2c4d6a6: je     2c4d6c9
    0x2c4d6a8: cmp    rbp,rax
    0x2c4d6ab: je     2c4d6c9
    0x2c4d6ad: mov    rdi,rbp
    0x2c4d6b0: mov    esi,r15d
    0x2c4d6b3: mov    rdx,r14
    0x2c4d6b6: add    rsp,0x8
    0x2c4d6ba: pop    rbx
    0x2c4d6bb: pop    r12
    0x2c4d6bd: pop    r13
    0x2c4d6bf: pop    r14
    0x2c4d6c1: pop    r15
    0x2c4d6c3: pop    rbp
    0x2c4d6c4: jmp    1e5a200 <GameCore::Congress::Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x2c4d6c9: add    rsp,0x8
    0x2c4d6cd: pop    rbx
    0x2c4d6ce: pop    r12
    0x2c4d6d0: pop    r13
    0x2c4d6d2: pop    r14
    0x2c4d6d4: pop    r15
    0x2c4d6d6: pop    rbp
    0x2c4d6d7: ret
    */
    ::xp2::unimplemented(0x2c4d630);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x2c4ff30
void Policy::Construct(const GameCore::Congress::Policy &) {
    /* XP2 assembly
    0x2c4ff30: mov    rax,QWORD PTR [rip+0xebf059]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c4ff37: add    rax,0x10
    0x2c4ff3b: mov    QWORD PTR [rdi],rax
    0x2c4ff3e: add    rdi,0x8
    0x2c4ff42: add    rsi,0x8
    0x2c4ff46: mov    edx,0x10c
    0x2c4ff4b: jmp    1e25e30 <memcpy@plt>
    */
    ::xp2::unimplemented(0x2c4ff30);
}

// XP2 pending 0x2c50a50
void Policy::Construct(GameCore::Congress::Policy &&) {
    /* XP2 assembly
    0x2c50a50: mov    rax,QWORD PTR [rip+0xebe539]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c50a57: add    rax,0x10
    0x2c50a5b: mov    QWORD PTR [rdi],rax
    0x2c50a5e: add    rdi,0x8
    0x2c50a62: add    rsi,0x8
    0x2c50a66: mov    edx,0x10c
    0x2c50a6b: jmp    1e25e30 <memcpy@plt>
    */
    ::xp2::unimplemented(0x2c50a50);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x280cdc0
String::Basic Resolution::GetTargetStringForUI() const {
    /* XP2 assembly
    0x280cdc0: push   rbx
    0x280cdc1: mov    rbx,rdi
    0x280cdc4: mov    rsi,QWORD PTR [rsi+0x208]
    0x280cdcb: test   rsi,rsi
    0x280cdce: je     280cddb
    0x280cdd0: mov    rax,QWORD PTR [rsi]
    0x280cdd3: mov    rdi,rbx
    0x280cdd6: call   QWORD PTR [rax+0x10]
    0x280cdd9: jmp    280cde3
    0x280cddb: mov    rdi,rbx
    0x280cdde: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x280cde3: mov    rax,rbx
    0x280cde6: pop    rbx
    0x280cde7: ret
    */
    ::xp2::unimplemented(0x280cdc0);
}

// XP2 pending 0x2c4f4c0
void Resolution::Destruct() {
    /* XP2 assembly
    0x2c4f4c0: add    rdi,0x208
    0x2c4f4c7: jmp    1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    */
    ::xp2::unimplemented(0x2c4f4c0);
}

// XP2 pending 0x2c50ec0
GameCore::Congress::Resolution & Resolution::Assign(const GameCore::Congress::Resolution &) {
    /* XP2 assembly
    0x2c50ec0: push   r14
    0x2c50ec2: push   rbx
    0x2c50ec3: sub    rsp,0x18
    0x2c50ec7: mov    r14,rsi
    0x2c50eca: mov    rbx,rdi
    0x2c50ecd: mov    edx,0x208
    0x2c50ed2: call   1e25e30 <memcpy@plt>
    0x2c50ed7: mov    rax,QWORD PTR [r14+0x208]
    0x2c50ede: mov    QWORD PTR [rsp+0x8],rax
    0x2c50ee3: mov    rcx,QWORD PTR [r14+0x210]
    0x2c50eea: mov    QWORD PTR [rsp+0x10],rcx
    0x2c50eef: test   rcx,rcx
    0x2c50ef2: je     2c50efd
    0x2c50ef4: lock add QWORD PTR [rcx+0x8],0x1
    0x2c50efd: mov    rcx,QWORD PTR [rbx+0x208]
    0x2c50f04: mov    QWORD PTR [rsp+0x8],rcx
    0x2c50f09: mov    QWORD PTR [rbx+0x208],rax
    0x2c50f10: mov    rax,QWORD PTR [rsp+0x10]
    0x2c50f15: mov    rcx,QWORD PTR [rbx+0x210]
    0x2c50f1c: mov    QWORD PTR [rsp+0x10],rcx
    0x2c50f21: mov    QWORD PTR [rbx+0x210],rax
    0x2c50f28: lea    rdi,[rsp+0x8]
    0x2c50f2d: call   1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    0x2c50f32: mov    rax,rbx
    0x2c50f35: add    rsp,0x18
    0x2c50f39: pop    rbx
    0x2c50f3a: pop    r14
    0x2c50f3c: ret
    */
    ::xp2::unimplemented(0x2c50ec0);
}

// XP2 pending 0x2c542a0
GameCore::Congress::Resolution & Resolution::Assign(GameCore::Congress::Resolution &&) {
    /* XP2 assembly
    0x2c542a0: push   r14
    0x2c542a2: push   rbx
    0x2c542a3: sub    rsp,0x18
    0x2c542a7: mov    r14,rsi
    0x2c542aa: mov    rbx,rdi
    0x2c542ad: mov    edx,0x208
    0x2c542b2: call   1e25e30 <memcpy@plt>
    0x2c542b7: mov    rax,QWORD PTR [r14+0x208]
    0x2c542be: mov    rcx,QWORD PTR [r14+0x210]
    0x2c542c5: xorps  xmm0,xmm0
    0x2c542c8: movups XMMWORD PTR [r14+0x208],xmm0
    0x2c542d0: mov    rdx,QWORD PTR [rbx+0x208]
    0x2c542d7: mov    QWORD PTR [rsp+0x8],rdx
    0x2c542dc: mov    QWORD PTR [rbx+0x208],rax
    0x2c542e3: mov    rax,QWORD PTR [rbx+0x210]
    0x2c542ea: mov    QWORD PTR [rsp+0x10],rax
    0x2c542ef: mov    QWORD PTR [rbx+0x210],rcx
    0x2c542f6: lea    rdi,[rsp+0x8]
    0x2c542fb: call   1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    0x2c54300: mov    rax,rbx
    0x2c54303: add    rsp,0x18
    0x2c54307: pop    rbx
    0x2c54308: pop    r14
    0x2c5430a: ret
    */
    ::xp2::unimplemented(0x2c542a0);
}

// XP2 pending 0x2c56780
void Resolution::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c56780: push   rbp
    0x2c56781: push   r15
    0x2c56783: push   r14
    0x2c56785: push   r13
    0x2c56787: push   r12
    0x2c56789: push   rbx
    0x2c5678a: push   rax
    0x2c5678b: mov    r14d,ecx
    0x2c5678e: mov    r15d,edx
    0x2c56791: mov    rbx,rsi
    0x2c56794: mov    rbp,rdi
    0x2c56797: test   rbx,rbx
    0x2c5679a: je     2c56804
    0x2c5679c: mov    rax,QWORD PTR [rbx]
    0x2c5679f: mov    rdi,rbx
    0x2c567a2: call   QWORD PTR [rax+0x38]
    0x2c567a5: test   al,al
    0x2c567a7: je     2c56804
    0x2c567a9: mov    rax,QWORD PTR [rbx]
    0x2c567ac: mov    r13,QWORD PTR [rax+0x10]
    0x2c567b0: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c567b5: mov    rdi,rax
    0x2c567b8: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c567bd: mov    r12d,eax
    0x2c567c0: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c567c5: mov    esi,DWORD PTR [rbp+0x0]
    0x2c567c8: mov    rdi,rax
    0x2c567cb: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c567d0: mov    rdi,rax
    0x2c567d3: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c567d8: mov    rcx,rax
    0x2c567db: lea    rsi,[rip+0x31dc18]        # 2f743fa <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0x8a>
    0x2c567e2: xor    eax,eax
    0x2c567e4: mov    rdi,rbx
    0x2c567e7: mov    edx,r12d
    0x2c567ea: mov    r8d,r15d
    0x2c567ed: mov    r9d,r14d
    0x2c567f0: mov    r11,r13
    0x2c567f3: add    rsp,0x8
    0x2c567f7: pop    rbx
    0x2c567f8: pop    r12
    0x2c567fa: pop    r13
    0x2c567fc: pop    r14
    0x2c567fe: pop    r15
    0x2c56800: pop    rbp
    0x2c56801: jmp    r11
    0x2c56804: add    rsp,0x8
    0x2c56808: pop    rbx
    0x2c56809: pop    r12
    0x2c5680b: pop    r13
    0x2c5680d: pop    r14
    0x2c5680f: pop    r15
    0x2c56811: pop    rbp
    0x2c56812: ret
    */
    ::xp2::unimplemented(0x2c56780);
}

// XP2 pending 0x2c56820
void Resolution::LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
    /* XP2 assembly
    0x2c56820: push   rbp
    0x2c56821: push   r15
    0x2c56823: push   r14
    0x2c56825: push   r13
    0x2c56827: push   r12
    0x2c56829: push   rbx
    0x2c5682a: push   rax
    0x2c5682b: mov    r14d,ecx
    0x2c5682e: mov    r15d,edx
    0x2c56831: mov    rbx,rsi
    0x2c56834: mov    rbp,rdi
    0x2c56837: test   rbx,rbx
    0x2c5683a: je     2c568a4
    0x2c5683c: mov    rax,QWORD PTR [rbx]
    0x2c5683f: mov    rdi,rbx
    0x2c56842: call   QWORD PTR [rax+0x38]
    0x2c56845: test   al,al
    0x2c56847: je     2c568a4
    0x2c56849: mov    rax,QWORD PTR [rbx]
    0x2c5684c: mov    r13,QWORD PTR [rax+0x10]
    0x2c56850: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c56855: mov    rdi,rax
    0x2c56858: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c5685d: mov    r12d,eax
    0x2c56860: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c56865: mov    esi,DWORD PTR [rbp+0x0]
    0x2c56868: mov    rdi,rax
    0x2c5686b: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c56870: mov    rdi,rax
    0x2c56873: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c56878: mov    rcx,rax
    0x2c5687b: lea    rsi,[rip+0x31db8e]        # 2f74410 <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0xa0>
    0x2c56882: xor    eax,eax
    0x2c56884: mov    rdi,rbx
    0x2c56887: mov    edx,r12d
    0x2c5688a: mov    r8d,r15d
    0x2c5688d: mov    r9d,r14d
    0x2c56890: mov    r11,r13
    0x2c56893: add    rsp,0x8
    0x2c56897: pop    rbx
    0x2c56898: pop    r12
    0x2c5689a: pop    r13
    0x2c5689c: pop    r14
    0x2c5689e: pop    r15
    0x2c568a0: pop    rbp
    0x2c568a1: jmp    r11
    0x2c568a4: add    rsp,0x8
    0x2c568a8: pop    rbx
    0x2c568a9: pop    r12
    0x2c568ab: pop    r13
    0x2c568ad: pop    r14
    0x2c568af: pop    r15
    0x2c568b1: pop    rbp
    0x2c568b2: ret
    */
    ::xp2::unimplemented(0x2c56820);
}

// XP2 pending 0x2c568c0
void Resolution::LogOptionsChosen(GameCore::PlayerTypes player, int option, int target) {
    /* XP2 assembly
    0x2c568c0: push   rbp
    0x2c568c1: push   r15
    0x2c568c3: push   r14
    0x2c568c5: push   r13
    0x2c568c7: push   r12
    0x2c568c9: push   rbx
    0x2c568ca: sub    rsp,0x18
    0x2c568ce: mov    r12d,ecx
    0x2c568d1: mov    r14d,edx
    0x2c568d4: mov    r15d,esi
    0x2c568d7: mov    rbx,rdi
    0x2c568da: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2c568df: mov    rcx,QWORD PTR [rax]
    0x2c568e2: mov    esi,0xab763662
    0x2c568e7: mov    rdi,rax
    0x2c568ea: call   QWORD PTR [rcx+0x48]
    0x2c568ed: mov    rbp,rax
    0x2c568f0: test   rbp,rbp
    0x2c568f3: je     2c56957
    0x2c568f5: mov    rax,QWORD PTR [rbp+0x0]
    0x2c568f9: mov    rdi,rbp
    0x2c568fc: call   QWORD PTR [rax+0x38]
    0x2c568ff: test   al,al
    0x2c56901: je     2c56957
    0x2c56903: mov    rax,QWORD PTR [rbp+0x0]
    0x2c56907: mov    rax,QWORD PTR [rax+0x10]
    0x2c5690b: mov    QWORD PTR [rsp+0x10],rax
    0x2c56910: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2c56915: mov    rdi,rax
    0x2c56918: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2c5691d: mov    r13d,eax
    0x2c56920: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x2c56925: mov    esi,DWORD PTR [rbx]
    0x2c56927: mov    rdi,rax
    0x2c5692a: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x2c5692f: mov    rdi,rax
    0x2c56932: call   1f224d0 <GameCore::Definition::Resolution::GetResolutionType() const@plt>
    0x2c56937: mov    rcx,rax
    0x2c5693a: mov    DWORD PTR [rsp],r12d
    0x2c5693e: lea    rsi,[rip+0x31dae3]        # 2f74428 <typeinfo name for GameCore::Congress::ResolutionUnitOperationTarget+0xb8>
    0x2c56945: xor    eax,eax
    0x2c56947: mov    rdi,rbp
    0x2c5694a: mov    edx,r13d
    0x2c5694d: mov    r8d,r15d
    0x2c56950: mov    r9d,r14d
    0x2c56953: call   QWORD PTR [rsp+0x10]
    0x2c56957: add    rsp,0x18
    0x2c5695b: pop    rbx
    0x2c5695c: pop    r12
    0x2c5695e: pop    r13
    0x2c56960: pop    r14
    0x2c56962: pop    r15
    0x2c56964: pop    rbp
    0x2c56965: ret
    */
    ::xp2::unimplemented(0x2c568c0);
}

// XP2 pending 0x2c58420
void Resolution::GetResolutionTargets(GameCore::PlayerTypes player, ::xp2::Type<"GameCore::Congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> >"> & output, ::xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const {
    /* XP2 assembly
    0x2c58420: cmp    esi,0x3f
    0x2c58423: ja     2c5843a
    0x2c58425: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c5842c: test   rdi,rdi
    0x2c5842f: je     2c5843a
    0x2c58431: mov    rax,QWORD PTR [rdi]
    0x2c58434: mov    rax,QWORD PTR [rax+0x20]
    0x2c58438: jmp    rax
    0x2c5843a: ret
    */
    ::xp2::unimplemented(0x2c58420);
}

// XP2 pending 0x2c58440
void Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes player, ::xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output) const {
    /* XP2 assembly
    0x2c58440: cmp    esi,0x3f
    0x2c58443: ja     2c5845a
    0x2c58445: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c5844c: test   rdi,rdi
    0x2c5844f: je     2c5845a
    0x2c58451: mov    rax,QWORD PTR [rdi]
    0x2c58454: mov    rax,QWORD PTR [rax+0x28]
    0x2c58458: jmp    rax
    0x2c5845a: ret
    */
    ::xp2::unimplemented(0x2c58440);
}

// XP2 pending 0x2c58460
void Resolution::GetChosenTargetsForUI(::xp2::Type<"Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64>"> & output) const {
    /* XP2 assembly
    0x2c58460: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c58467: mov    rax,QWORD PTR [rdi]
    0x2c5846a: mov    rax,QWORD PTR [rax+0x150]
    0x2c58471: jmp    rax
    */
    ::xp2::unimplemented(0x2c58460);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x2c61860
void ResolutionTarget::Construct() {
    /* XP2 assembly
    0x2c61860: mov    rax,QWORD PTR [rip+0xeb6f49]        # 3b187b0 <vtable for GameCore::Congress::ResolutionTarget+0x2f118>
    0x2c61867: add    rax,0x10
    0x2c6186b: mov    QWORD PTR [rdi],rax
    0x2c6186e: ret
    */
    ::xp2::unimplemented(0x2c61860);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x2037af0
uint32_t ResolutionDefinition::GetAITargetChooserHash() const {
    /* XP2 assembly
    0x2037af0: mov    eax,DWORD PTR [rdi+0x20]
    0x2037af3: ret
    */
    ::xp2::unimplemented(0x2037af0);
}

// XP2 pending 0x210e420
int32_t ResolutionDefinition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e420: mov    eax,DWORD PTR [rdi+0x10]
    0x210e423: ret
    */
    ::xp2::unimplemented(0x210e420);
}

// XP2 pending 0x2214980
void ResolutionDefinition::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    /* XP2 assembly
    0x2214980: push   r14
    0x2214982: push   rbx
    0x2214983: push   rax
    0x2214984: mov    rbx,rdi
    0x2214987: test   rsi,rsi
    0x221498a: je     22149b6
    0x221498c: mov    r14,rsp
    0x221498f: mov    rdi,r14
    0x2214992: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214997: add    rbx,0x48
    0x221499b: mov    rdi,rbx
    0x221499e: mov    rsi,r14
    0x22149a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22149a6: mov    rdi,rsp
    0x22149a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22149ae: add    rsp,0x8
    0x22149b2: pop    rbx
    0x22149b3: pop    r14
    0x22149b5: ret
    0x22149b6: add    rbx,0x48
    0x22149ba: mov    rdi,rbx
    0x22149bd: add    rsp,0x8
    0x22149c1: pop    rbx
    0x22149c2: pop    r14
    0x22149c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22149c9: mov    rbx,rax
    0x22149cc: mov    rdi,rsp
    0x22149cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22149d4: mov    rdi,rbx
    0x22149d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214980);
}

// XP2 pending 0x22149e0
void ResolutionDefinition::SetAITargetChooser(const char * aITargetChooser) {
    /* XP2 assembly
    0x22149e0: push   r15
    0x22149e2: push   r14
    0x22149e4: push   rbx
    0x22149e5: sub    rsp,0x10
    0x22149e9: mov    rbx,rsi
    0x22149ec: mov    r14,rdi
    0x22149ef: test   rbx,rbx
    0x22149f2: je     2214a24
    0x22149f4: lea    r15,[rsp+0x8]
    0x22149f9: mov    rdi,r15
    0x22149fc: mov    rsi,rbx
    0x22149ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214a04: lea    rdi,[r14+0x58]
    0x2214a08: mov    rsi,r15
    0x2214a0b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214a10: lea    rdi,[rsp+0x8]
    0x2214a15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a1a: mov    rdi,rbx
    0x2214a1d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214a22: jmp    2214a2f
    0x2214a24: lea    rdi,[r14+0x58]
    0x2214a28: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214a2d: xor    eax,eax
    0x2214a2f: mov    DWORD PTR [r14+0x20],eax
    0x2214a33: add    rsp,0x10
    0x2214a37: pop    rbx
    0x2214a38: pop    r14
    0x2214a3a: pop    r15
    0x2214a3c: ret
    0x2214a3d: mov    rbx,rax
    0x2214a40: lea    rdi,[rsp+0x8]
    0x2214a45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a4a: mov    rdi,rbx
    0x2214a4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22149e0);
}

// XP2 pending 0x2214a60
void ResolutionDefinition::SetEarliestEra(const char * earliestEra) {
    /* XP2 assembly
    0x2214a60: push   r15
    0x2214a62: push   r14
    0x2214a64: push   rbx
    0x2214a65: sub    rsp,0x10
    0x2214a69: mov    rbx,rsi
    0x2214a6c: mov    r14,rdi
    0x2214a6f: test   rbx,rbx
    0x2214a72: je     2214aa4
    0x2214a74: lea    r15,[rsp+0x8]
    0x2214a79: mov    rdi,r15
    0x2214a7c: mov    rsi,rbx
    0x2214a7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214a84: lea    rdi,[r14+0x68]
    0x2214a88: mov    rsi,r15
    0x2214a8b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214a90: lea    rdi,[rsp+0x8]
    0x2214a95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214a9a: mov    rdi,rbx
    0x2214a9d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214aa2: jmp    2214aaf
    0x2214aa4: lea    rdi,[r14+0x68]
    0x2214aa8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214aad: xor    eax,eax
    0x2214aaf: mov    DWORD PTR [r14+0x24],eax
    0x2214ab3: add    rsp,0x10
    0x2214ab7: pop    rbx
    0x2214ab8: pop    r14
    0x2214aba: pop    r15
    0x2214abc: ret
    0x2214abd: mov    rbx,rax
    0x2214ac0: lea    rdi,[rsp+0x8]
    0x2214ac5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214aca: mov    rdi,rbx
    0x2214acd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214a60);
}

// XP2 pending 0x2214ae0
void ResolutionDefinition::SetEffect1Description(const char * effect1Description) {
    /* XP2 assembly
    0x2214ae0: push   r14
    0x2214ae2: push   rbx
    0x2214ae3: push   rax
    0x2214ae4: mov    rbx,rdi
    0x2214ae7: test   rsi,rsi
    0x2214aea: je     2214b16
    0x2214aec: mov    r14,rsp
    0x2214aef: mov    rdi,r14
    0x2214af2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214af7: add    rbx,0x78
    0x2214afb: mov    rdi,rbx
    0x2214afe: mov    rsi,r14
    0x2214b01: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214b06: mov    rdi,rsp
    0x2214b09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b0e: add    rsp,0x8
    0x2214b12: pop    rbx
    0x2214b13: pop    r14
    0x2214b15: ret
    0x2214b16: add    rbx,0x78
    0x2214b1a: mov    rdi,rbx
    0x2214b1d: add    rsp,0x8
    0x2214b21: pop    rbx
    0x2214b22: pop    r14
    0x2214b24: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214b29: mov    rbx,rax
    0x2214b2c: mov    rdi,rsp
    0x2214b2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b34: mov    rdi,rbx
    0x2214b37: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214ae0);
}

// XP2 pending 0x2214b40
void ResolutionDefinition::SetEffect2Description(const char * effect2Description) {
    /* XP2 assembly
    0x2214b40: push   r14
    0x2214b42: push   rbx
    0x2214b43: push   rax
    0x2214b44: mov    rbx,rdi
    0x2214b47: test   rsi,rsi
    0x2214b4a: je     2214b79
    0x2214b4c: mov    r14,rsp
    0x2214b4f: mov    rdi,r14
    0x2214b52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214b57: add    rbx,0x88
    0x2214b5e: mov    rdi,rbx
    0x2214b61: mov    rsi,r14
    0x2214b64: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214b69: mov    rdi,rsp
    0x2214b6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b71: add    rsp,0x8
    0x2214b75: pop    rbx
    0x2214b76: pop    r14
    0x2214b78: ret
    0x2214b79: add    rbx,0x88
    0x2214b80: mov    rdi,rbx
    0x2214b83: add    rsp,0x8
    0x2214b87: pop    rbx
    0x2214b88: pop    r14
    0x2214b8a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214b8f: mov    rbx,rax
    0x2214b92: mov    rdi,rsp
    0x2214b95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214b9a: mov    rdi,rbx
    0x2214b9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214b40);
}

// XP2 pending 0x2214bb0
void ResolutionDefinition::SetLatestEra(const char * latestEra) {
    /* XP2 assembly
    0x2214bb0: push   r15
    0x2214bb2: push   r14
    0x2214bb4: push   rbx
    0x2214bb5: sub    rsp,0x10
    0x2214bb9: mov    rbx,rsi
    0x2214bbc: mov    r14,rdi
    0x2214bbf: test   rbx,rbx
    0x2214bc2: je     2214bf7
    0x2214bc4: lea    r15,[rsp+0x8]
    0x2214bc9: mov    rdi,r15
    0x2214bcc: mov    rsi,rbx
    0x2214bcf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214bd4: lea    rdi,[r14+0x98]
    0x2214bdb: mov    rsi,r15
    0x2214bde: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214be3: lea    rdi,[rsp+0x8]
    0x2214be8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214bed: mov    rdi,rbx
    0x2214bf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214bf5: jmp    2214c05
    0x2214bf7: lea    rdi,[r14+0x98]
    0x2214bfe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214c03: xor    eax,eax
    0x2214c05: mov    DWORD PTR [r14+0x28],eax
    0x2214c09: add    rsp,0x10
    0x2214c0d: pop    rbx
    0x2214c0e: pop    r14
    0x2214c10: pop    r15
    0x2214c12: ret
    0x2214c13: mov    rbx,rax
    0x2214c16: lea    rdi,[rsp+0x8]
    0x2214c1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214c20: mov    rdi,rbx
    0x2214c23: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214bb0);
}

// XP2 pending 0x2214c30
void ResolutionDefinition::SetName(const char * name) {
    /* XP2 assembly
    0x2214c30: add    rdi,0x30
    0x2214c34: test   rsi,rsi
    0x2214c37: je     2214c3e
    0x2214c39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214c3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2214c30);
}

// XP2 pending 0x2214c50
void ResolutionDefinition::SetResolutionType(const char * resolutionType) {
    /* XP2 assembly
    0x2214c50: push   r14
    0x2214c52: push   rbx
    0x2214c53: push   rax
    0x2214c54: mov    rbx,rsi
    0x2214c57: mov    r14,rdi
    0x2214c5a: lea    rdi,[r14+0x38]
    0x2214c5e: test   rbx,rbx
    0x2214c61: je     2214c75
    0x2214c63: mov    rsi,rbx
    0x2214c66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214c6b: mov    rdi,rbx
    0x2214c6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214c73: jmp    2214c7c
    0x2214c75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2214c7a: xor    eax,eax
    0x2214c7c: mov    DWORD PTR [r14+0x18],eax
    0x2214c80: add    rsp,0x8
    0x2214c84: pop    rbx
    0x2214c85: pop    r14
    0x2214c87: ret
    */
    ::xp2::unimplemented(0x2214c50);
}

// XP2 pending 0x2214c90
void ResolutionDefinition::SetTargetKind(const char * targetKind) {
    /* XP2 assembly
    0x2214c90: push   r14
    0x2214c92: push   rbx
    0x2214c93: push   rax
    0x2214c94: mov    rbx,rsi
    0x2214c97: mov    r14,rdi
    0x2214c9a: lea    rdi,[r14+0x40]
    0x2214c9e: test   rbx,rbx
    0x2214ca1: je     2214cb5
    0x2214ca3: mov    rsi,rbx
    0x2214ca6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214cab: mov    rdi,rbx
    0x2214cae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2214cb3: jmp    2214cbc
    0x2214cb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2214cba: xor    eax,eax
    0x2214cbc: mov    DWORD PTR [r14+0x1c],eax
    0x2214cc0: add    rsp,0x8
    0x2214cc4: pop    rbx
    0x2214cc5: pop    r14
    0x2214cc7: ret
    */
    ::xp2::unimplemented(0x2214c90);
}

// XP2 pending 0x2214cd0
void ResolutionDefinition::SetValidationLua(const char * validationLua) {
    /* XP2 assembly
    0x2214cd0: push   r14
    0x2214cd2: push   rbx
    0x2214cd3: push   rax
    0x2214cd4: mov    rbx,rdi
    0x2214cd7: test   rsi,rsi
    0x2214cda: je     2214d09
    0x2214cdc: mov    r14,rsp
    0x2214cdf: mov    rdi,r14
    0x2214ce2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2214ce7: add    rbx,0xa8
    0x2214cee: mov    rdi,rbx
    0x2214cf1: mov    rsi,r14
    0x2214cf4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2214cf9: mov    rdi,rsp
    0x2214cfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214d01: add    rsp,0x8
    0x2214d05: pop    rbx
    0x2214d06: pop    r14
    0x2214d08: ret
    0x2214d09: add    rbx,0xa8
    0x2214d10: mov    rdi,rbx
    0x2214d13: add    rsp,0x8
    0x2214d17: pop    rbx
    0x2214d18: pop    r14
    0x2214d1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2214d1f: mov    rbx,rax
    0x2214d22: mov    rdi,rsp
    0x2214d25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2214d2a: mov    rdi,rbx
    0x2214d2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2214cd0);
}

// XP2 pending 0x226b060
void ResolutionDefinition::Construct() {
    /* XP2 assembly
    0x226b060: push   rbp
    0x226b061: push   r15
    0x226b063: push   r14
    0x226b065: push   r13
    0x226b067: push   r12
    0x226b069: push   rbx
    0x226b06a: sub    rsp,0x28
    0x226b06e: mov    rbx,rdi
    0x226b071: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226b076: mov    rax,QWORD PTR [rip+0x18b0a4b]        # 3b1bac8 <vtable for GameCore::Definition::Resolution+0xf4aa0>
    0x226b07d: add    rax,0x10
    0x226b081: mov    QWORD PTR [rbx],rax
    0x226b084: lea    r14,[rbx+0x30]
    0x226b088: mov    rdi,r14
    0x226b08b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b090: lea    rbp,[rbx+0x38]
    0x226b094: mov    rdi,rbp
    0x226b097: mov    QWORD PTR [rsp+0x20],r14
    0x226b09c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b0a1: lea    r15,[rbx+0x40]
    0x226b0a5: mov    rdi,r15
    0x226b0a8: mov    QWORD PTR [rsp+0x18],rbp
    0x226b0ad: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226b0b2: lea    r12,[rbx+0x48]
    0x226b0b6: mov    rdi,r12
    0x226b0b9: mov    QWORD PTR [rsp+0x10],r15
    0x226b0be: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0c3: lea    rbp,[rbx+0x58]
    0x226b0c7: mov    rdi,rbp
    0x226b0ca: mov    QWORD PTR [rsp+0x8],r12
    0x226b0cf: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0d4: lea    r14,[rbx+0x68]
    0x226b0d8: mov    rdi,r14
    0x226b0db: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0e0: lea    r15,[rbx+0x78]
    0x226b0e4: mov    rdi,r15
    0x226b0e7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0ec: lea    r12,[rbx+0x88]
    0x226b0f3: mov    rdi,r12
    0x226b0f6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b0fb: lea    r13,[rbx+0x98]
    0x226b102: mov    rdi,r13
    0x226b105: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b10a: lea    rdi,[rbx+0xa8]
    0x226b111: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226b116: lea    rdi,[rbx+0xc0]
    0x226b11d: call   1e0ac60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::DefinitionReferenceCollection()@plt>
    0x226b122: add    rbx,0xd8
    0x226b129: mov    rdi,rbx
    0x226b12c: add    rsp,0x28
    0x226b130: pop    rbx
    0x226b131: pop    r12
    0x226b133: pop    r13
    0x226b135: pop    r14
    0x226b137: pop    r15
    0x226b139: pop    rbp
    0x226b13a: jmp    1eb6ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::DefinitionReferenceCollection()@plt>
    0x226b13f: mov    QWORD PTR [rsp],rax
    0x226b143: mov    rdi,r13
    0x226b146: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b14b: jmp    226b151
    0x226b14d: mov    QWORD PTR [rsp],rax
    0x226b151: mov    rdi,r12
    0x226b154: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b159: jmp    226b15f
    0x226b15b: mov    QWORD PTR [rsp],rax
    0x226b15f: mov    rdi,r15
    0x226b162: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b167: jmp    226b16d
    0x226b169: mov    QWORD PTR [rsp],rax
    0x226b16d: mov    rdi,r14
    0x226b170: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b175: jmp    226b17b
    0x226b177: mov    QWORD PTR [rsp],rax
    0x226b17b: mov    rdi,rbp
    0x226b17e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b183: mov    rdi,QWORD PTR [rsp+0x8]
    0x226b188: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x226b18d: mov    rdi,QWORD PTR [rsp+0x10]
    0x226b192: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b197: mov    rdi,QWORD PTR [rsp+0x18]
    0x226b19c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b1a1: mov    rdi,QWORD PTR [rsp+0x20]
    0x226b1a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226b1ab: mov    rdi,rbx
    0x226b1ae: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226b1b3: mov    rdi,QWORD PTR [rsp]
    0x226b1b7: call   1f76d40 <_Unwind_Resume@plt>
    0x226b1bc: mov    QWORD PTR [rsp],rax
    0x226b1c0: jmp    226b183
    0x226b1c2: mov    QWORD PTR [rsp],rax
    0x226b1c6: jmp    226b18d
    0x226b1c8: mov    QWORD PTR [rsp],rax
    0x226b1cc: jmp    226b197
    0x226b1ce: mov    QWORD PTR [rsp],rax
    0x226b1d2: jmp    226b1a1
    0x226b1d4: mov    QWORD PTR [rsp],rax
    0x226b1d8: jmp    226b1ab
    */
    ::xp2::unimplemented(0x226b060);
}

// XP2 pending 0x226b1e0
void ResolutionDefinition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226b1e0: mov    DWORD PTR [rdi+0x10],esi
    0x226b1e3: ret
    */
    ::xp2::unimplemented(0x226b1e0);
}

// XP2 pending 0x226b1f0
void ResolutionDefinition::SetIsInjectionOnly(bool injectionOnly) {
    /* XP2 assembly
    0x226b1f0: mov    al,BYTE PTR [rdi+0xb8]
    0x226b1f6: and    al,0xfe
    0x226b1f8: or     al,sil
    0x226b1fb: mov    BYTE PTR [rdi+0xb8],al
    0x226b201: ret
    */
    ::xp2::unimplemented(0x226b1f0);
}

// XP2 pending 0x227f9e0
// XP2 pending 0x227fa80
void ResolutionDefinition::Destruct() {
    /* XP2 assembly
    0x227f9e0: push   rbx
    0x227f9e1: mov    rbx,rdi
    0x227f9e4: mov    rax,QWORD PTR [rip+0x189c0dd]        # 3b1bac8 <vtable for GameCore::Definition::Resolution+0xf4aa0>
    0x227f9eb: add    rax,0x10
    0x227f9ef: mov    QWORD PTR [rbx],rax
    0x227f9f2: lea    rdi,[rbx+0xd8]
    0x227f9f9: call   1e262b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::~DefinitionReferenceCollection()@plt>
    0x227f9fe: lea    rdi,[rbx+0xc0]
    0x227fa05: call   1f52a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::~DefinitionReferenceCollection()@plt>
    0x227fa0a: lea    rdi,[rbx+0xa8]
    0x227fa11: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa16: lea    rdi,[rbx+0x98]
    0x227fa1d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa22: lea    rdi,[rbx+0x88]
    0x227fa29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa2e: lea    rdi,[rbx+0x78]
    0x227fa32: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa37: lea    rdi,[rbx+0x68]
    0x227fa3b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa40: lea    rdi,[rbx+0x58]
    0x227fa44: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa49: lea    rdi,[rbx+0x48]
    0x227fa4d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fa52: lea    rdi,[rbx+0x40]
    0x227fa56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa5b: lea    rdi,[rbx+0x38]
    0x227fa5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa64: lea    rdi,[rbx+0x30]
    0x227fa68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fa6d: mov    rdi,rbx
    0x227fa70: pop    rbx
    0x227fa71: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fa80: push   rbx
    0x227fa81: mov    rbx,rdi
    0x227fa84: call   1e5e110 <GameCore::Definition::Resolution::~Resolution()@plt>
    0x227fa89: mov    rdi,rbx
    0x227fa8c: pop    rbx
    0x227fa8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f9e0);
}

// XP2 pending 0x22fc1a0
void ResolutionDefinition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fc1a0: mov    DWORD PTR [rdi+0x14],esi
    0x22fc1a3: ret
    */
    ::xp2::unimplemented(0x22fc1a0);
}

// XP2 pending 0x231dcf0
void ResolutionDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231dcf0: push   r14
    0x231dcf2: push   rbx
    0x231dcf3: push   rax
    0x231dcf4: mov    r14,rsi
    0x231dcf7: mov    rbx,rdi
    0x231dcfa: call   1e223a0 <GameCore::Definition::Resolution::GetTypeName() const@plt>
    0x231dcff: mov    rdi,rbx
    0x231dd02: mov    rsi,r14
    0x231dd05: mov    rdx,rax
    0x231dd08: add    rsp,0x8
    0x231dd0c: pop    rbx
    0x231dd0d: pop    r14
    0x231dd0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231dcf0);
}

// XP2 pending 0x231f4e0
void ResolutionDefinition::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x231f4e0: add    rdi,0xc0
    0x231f4e7: jmp    1e7c4f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    ::xp2::unimplemented(0x231f4e0);
}

// XP2 pending 0x231f7d0
void ResolutionDefinition::SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    /* XP2 assembly
    0x231f7d0: add    rdi,0xd8
    0x231f7d7: jmp    1eaf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    */
    ::xp2::unimplemented(0x231f7d0);
}

// XP2 pending 0x280cd30
uint32_t ResolutionDefinition::GetResolutionTypeHash() const {
    /* XP2 assembly
    0x280cd30: mov    eax,DWORD PTR [rdi+0x18]
    0x280cd33: ret
    */
    ::xp2::unimplemented(0x280cd30);
}

// XP2 pending 0x280cd60
const char * ResolutionDefinition::GetEffect1Description() const {
    /* XP2 assembly
    0x280cd60: push   rbx
    0x280cd61: mov    rbx,rdi
    0x280cd64: add    rbx,0x78
    0x280cd68: mov    rdi,rbx
    0x280cd6b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x280cd70: test   al,al
    0x280cd72: je     280cd85
    0x280cd74: mov    rdi,rbx
    0x280cd77: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x280cd7c: mov    rdi,rax
    0x280cd7f: pop    rbx
    0x280cd80: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280cd85: xor    eax,eax
    0x280cd87: pop    rbx
    0x280cd88: ret
    */
    ::xp2::unimplemented(0x280cd60);
}

// XP2 pending 0x280cd90
const char * ResolutionDefinition::GetEffect2Description() const {
    /* XP2 assembly
    0x280cd90: push   rbx
    0x280cd91: mov    rbx,rdi
    0x280cd94: add    rbx,0x88
    0x280cd9b: mov    rdi,rbx
    0x280cd9e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x280cda3: test   al,al
    0x280cda5: je     280cdb8
    0x280cda7: mov    rdi,rbx
    0x280cdaa: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x280cdaf: mov    rdi,rax
    0x280cdb2: pop    rbx
    0x280cdb3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x280cdb8: xor    eax,eax
    0x280cdba: pop    rbx
    0x280cdbb: ret
    */
    ::xp2::unimplemented(0x280cd90);
}

// XP2 pending 0x295e110
const char * ResolutionDefinition::GetName() const {
    /* XP2 assembly
    0x295e110: add    rdi,0x30
    0x295e114: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295e110);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x21d5ab0
::xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> Emergency::begin() const {
    /* XP2 assembly
    0x21d5ab0: add    rdi,0x30
    0x21d5ab4: jmp    1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    ::xp2::unimplemented(0x21d5ab0);
}

// XP2 pending 0x21d5ac0
::xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator"> Emergency::End() const {
    /* XP2 assembly
    0x21d5ac0: add    rdi,0x30
    0x21d5ac4: jmp    1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    ::xp2::unimplemented(0x21d5ac0);
}

// XP2 pending 0x272ecf0
bool Emergency::GetStatus(unsigned int uIndex) const {
    /* XP2 assembly
    0x272ecf0: push   rbp
    0x272ecf1: push   rbx
    0x272ecf2: push   rax
    0x272ecf3: mov    ebp,esi
    0x272ecf5: mov    rbx,rdi
    0x272ecf8: add    rbx,0x60
    0x272ecfc: mov    rdi,rbx
    0x272ecff: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x272ed04: cmp    eax,ebp
    0x272ed06: jbe    272ed1a
    0x272ed08: mov    esi,ebp
    0x272ed0a: mov    rdi,rbx
    0x272ed0d: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x272ed12: cmp    BYTE PTR [rax],0x0
    0x272ed15: setne  al
    0x272ed18: jmp    272ed1c
    0x272ed1a: xor    eax,eax
    0x272ed1c: add    rsp,0x8
    0x272ed20: pop    rbx
    0x272ed21: pop    rbp
    0x272ed22: ret
    */
    ::xp2::unimplemented(0x272ecf0);
}

// XP2 pending 0x2938ee0
void Emergency::Destruct() {
    /* XP2 assembly
    0x2938ee0: push   rbx
    0x2938ee1: mov    rbx,rdi
    0x2938ee4: lea    rdi,[rbx+0x98]
    0x2938eeb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938ef0: lea    rdi,[rbx+0x78]
    0x2938ef4: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938ef9: lea    rdi,[rbx+0x60]
    0x2938efd: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f02: lea    rdi,[rbx+0x48]
    0x2938f06: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f0b: lea    rdi,[rbx+0x30]
    0x2938f0f: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2938f14: add    rbx,0x18
    0x2938f18: mov    rdi,rbx
    0x2938f1b: pop    rbx
    0x2938f1c: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2938ee0);
}

// XP2 pending 0x2939c50
GameCore::Emergency::Instance & Emergency::Assign(const GameCore::Emergency::Instance &) {
    /* XP2 assembly
    0x2939c50: push   r14
    0x2939c52: push   rbx
    0x2939c53: push   rax
    0x2939c54: mov    rbx,rsi
    0x2939c57: mov    r14,rdi
    0x2939c5a: mov    al,BYTE PTR [rbx+0x12]
    0x2939c5d: mov    BYTE PTR [r14+0x12],al
    0x2939c61: movzx  eax,WORD PTR [rbx+0x10]
    0x2939c65: mov    WORD PTR [r14+0x10],ax
    0x2939c6a: movups xmm0,XMMWORD PTR [rbx]
    0x2939c6d: movups XMMWORD PTR [r14],xmm0
    0x2939c71: lea    rdi,[r14+0x18]
    0x2939c75: lea    rsi,[rbx+0x18]
    0x2939c79: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c7e: lea    rdi,[r14+0x30]
    0x2939c82: lea    rsi,[rbx+0x30]
    0x2939c86: call   1e228d0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c8b: lea    rdi,[r14+0x48]
    0x2939c8f: lea    rsi,[rbx+0x48]
    0x2939c93: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939c98: lea    rdi,[r14+0x60]
    0x2939c9c: lea    rsi,[rbx+0x60]
    0x2939ca0: call   1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939ca5: lea    rdi,[r14+0x78]
    0x2939ca9: lea    rsi,[rbx+0x78]
    0x2939cad: call   1eb0f10 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939cb2: mov    eax,DWORD PTR [rbx+0x90]
    0x2939cb8: mov    DWORD PTR [r14+0x90],eax
    0x2939cbf: lea    rdi,[r14+0x98]
    0x2939cc6: add    rbx,0x98
    0x2939ccd: mov    rsi,rbx
    0x2939cd0: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2939cd5: mov    rax,r14
    0x2939cd8: add    rsp,0x8
    0x2939cdc: pop    rbx
    0x2939cdd: pop    r14
    0x2939cdf: ret
    */
    ::xp2::unimplemented(0x2939c50);
}

} // namespace c6::congress

namespace c6::congress {

// XP2 pending 0x2a65ae0
GameCore::Player::Congress * Player::Create() {
    /* XP2 assembly
    0x2a65ae0: push   rbp
    0x2a65ae1: push   r14
    0x2a65ae3: push   rbx
    0x2a65ae4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2a65ae9: mov    ebp,eax
    0x2a65aeb: lea    rdx,[rip+0x4f172a]        # 2f5721c <typeinfo name for GameCore::Player::Congress+0x1c>
    0x2a65af2: mov    edi,0x2d8
    0x2a65af7: mov    ecx,0x7a
    0x2a65afc: mov    r8d,0x33
    0x2a65b02: xor    r9d,r9d
    0x2a65b05: mov    esi,ebp
    0x2a65b07: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2a65b0c: mov    rbx,rax
    0x2a65b0f: mov    rdi,rbx
    0x2a65b12: call   1e89710 <GameCore::Player::Congress::Congress()@plt>
    0x2a65b17: mov    rax,rbx
    0x2a65b1a: pop    rbx
    0x2a65b1b: pop    r14
    0x2a65b1d: pop    rbp
    0x2a65b1e: ret
    0x2a65b1f: mov    r14,rax
    0x2a65b22: lea    rdx,[rip+0x4f16f3]        # 2f5721c <typeinfo name for GameCore::Player::Congress+0x1c>
    0x2a65b29: mov    ecx,0x7a
    0x2a65b2e: mov    r8d,0x33
    0x2a65b34: xor    r9d,r9d
    0x2a65b37: mov    rdi,rbx
    0x2a65b3a: mov    esi,ebp
    0x2a65b3c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2a65b41: mov    rdi,r14
    0x2a65b44: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a65ae0);
}

// XP2 pending 0x2a65b50
void Player::Construct() {
    /* XP2 assembly
    0x2a65b50: push   rbp
    0x2a65b51: push   r15
    0x2a65b53: push   r14
    0x2a65b55: push   r13
    0x2a65b57: push   r12
    0x2a65b59: push   rbx
    0x2a65b5a: sub    rsp,0xa8
    0x2a65b61: mov    rbx,rdi
    0x2a65b64: call   1ea9d10 <GameCore::Player::Component::IInstance::IInstance()@plt>
    0x2a65b69: mov    rax,QWORD PTR [rip+0x10b6bc8]        # 3b1c738 <vtable for GameCore::Player::Congress+0x46368>
    0x2a65b70: add    rax,0x10
    0x2a65b74: mov    QWORD PTR [rbx],rax
    0x2a65b77: lea    rdi,[rbx+0x18]
    0x2a65b7b: mov    QWORD PTR [rsp+0xa0],rdi
    0x2a65b83: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2a65b88: lea    rsi,[rip+0x4f16d8]        # 2f57267 <typeinfo name for GameCore::Player::Congress+0x67>
    0x2a65b8f: lea    rdi,[rsp+0x10]
    0x2a65b94: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65b99: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2a65b9e: lea    r15,[rbx+0x20]
    0x2a65ba2: lea    rdx,[rsp+0x10]
    0x2a65ba7: mov    rdi,r15
    0x2a65baa: mov    rsi,rbx
    0x2a65bad: mov    rcx,rax
    0x2a65bb0: call   1e4ea40 <FAutoArchiveClassContainer<GameCore::Player::Congress>::FAutoArchiveClassContainer(GameCore::Player::Congress&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2a65bb5: lea    rdi,[rsp+0x10]
    0x2a65bba: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65bbf: lea    rsi,[rip+0x4f16b2]        # 2f57278 <typeinfo name for GameCore::Player::Congress+0x78>
    0x2a65bc6: lea    rdi,[rsp+0x10]
    0x2a65bcb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65bd0: lea    r14,[rbx+0xb8]
    0x2a65bd7: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65bdf: lea    rsi,[rsp+0x10]
    0x2a65be4: lea    rcx,[rsp+0xc]
    0x2a65be9: xor    r8d,r8d
    0x2a65bec: mov    rdi,r14
    0x2a65bef: mov    rdx,r15
    0x2a65bf2: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65bf7: lea    rdi,[rsp+0x10]
    0x2a65bfc: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c01: lea    rsi,[rip+0x4f167f]        # 2f57287 <typeinfo name for GameCore::Player::Congress+0x87>
    0x2a65c08: lea    rdi,[rsp+0x10]
    0x2a65c0d: mov    QWORD PTR [rsp+0x98],r14
    0x2a65c15: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65c1a: lea    r12,[rbx+0xd0]
    0x2a65c21: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65c29: lea    rsi,[rsp+0x10]
    0x2a65c2e: lea    rcx,[rsp+0xc]
    0x2a65c33: xor    r8d,r8d
    0x2a65c36: mov    rdi,r12
    0x2a65c39: mov    rdx,r15
    0x2a65c3c: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65c41: lea    rdi,[rsp+0x10]
    0x2a65c46: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c4b: lea    rsi,[rip+0x4f1646]        # 2f57298 <typeinfo name for GameCore::Player::Congress+0x98>
    0x2a65c52: lea    rdi,[rsp+0x10]
    0x2a65c57: mov    QWORD PTR [rsp+0x90],r12
    0x2a65c5f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65c64: lea    r13,[rbx+0xe8]
    0x2a65c6b: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65c73: lea    rsi,[rsp+0x10]
    0x2a65c78: lea    rcx,[rsp+0xc]
    0x2a65c7d: xor    r8d,r8d
    0x2a65c80: mov    rdi,r13
    0x2a65c83: mov    rdx,r15
    0x2a65c86: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65c8b: lea    rdi,[rsp+0x10]
    0x2a65c90: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65c95: lea    rsi,[rip+0x4f161b]        # 2f572b7 <typeinfo name for GameCore::Player::Congress+0xb7>
    0x2a65c9c: lea    rdi,[rsp+0x10]
    0x2a65ca1: mov    QWORD PTR [rsp+0x88],r13
    0x2a65ca9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65cae: lea    rbp,[rbx+0x100]
    0x2a65cb5: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65cbd: lea    rsi,[rsp+0x10]
    0x2a65cc2: lea    rcx,[rsp+0xc]
    0x2a65cc7: xor    r8d,r8d
    0x2a65cca: mov    rdi,rbp
    0x2a65ccd: mov    rdx,r15
    0x2a65cd0: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65cd5: lea    rdi,[rsp+0x10]
    0x2a65cda: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65cdf: lea    rsi,[rip+0x4f15e6]        # 2f572cc <typeinfo name for GameCore::Player::Congress+0xcc>
    0x2a65ce6: lea    rdi,[rsp+0x10]
    0x2a65ceb: mov    QWORD PTR [rsp+0x80],rbp
    0x2a65cf3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65cf8: lea    rdi,[rbx+0x118]
    0x2a65cff: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65d07: lea    rsi,[rsp+0x10]
    0x2a65d0c: lea    rcx,[rsp+0xc]
    0x2a65d11: xor    r8d,r8d
    0x2a65d14: mov    QWORD PTR [rsp+0x78],rdi
    0x2a65d19: mov    rdx,r15
    0x2a65d1c: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65d21: lea    rdi,[rsp+0x10]
    0x2a65d26: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65d2b: lea    rsi,[rip+0x4f15b5]        # 2f572e7 <typeinfo name for GameCore::Player::Congress+0xe7>
    0x2a65d32: lea    rdi,[rsp+0x10]
    0x2a65d37: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65d3c: lea    rdi,[rbx+0x130]
    0x2a65d43: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65d4b: lea    rsi,[rsp+0x10]
    0x2a65d50: lea    rcx,[rsp+0xc]
    0x2a65d55: xor    r8d,r8d
    0x2a65d58: mov    QWORD PTR [rsp+0x70],rdi
    0x2a65d5d: mov    rdx,r15
    0x2a65d60: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65d65: lea    rdi,[rsp+0x10]
    0x2a65d6a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65d6f: lea    rsi,[rip+0x4f158c]        # 2f57302 <typeinfo name for GameCore::Player::Congress+0x102>
    0x2a65d76: lea    rdi,[rsp+0x10]
    0x2a65d7b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65d80: lea    rdi,[rbx+0x148]
    0x2a65d87: lea    rsi,[rsp+0x10]
    0x2a65d8c: mov    QWORD PTR [rsp+0x68],rdi
    0x2a65d91: mov    rdx,r15
    0x2a65d94: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65d99: lea    rdi,[rsp+0x10]
    0x2a65d9e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65da3: lea    rsi,[rip+0x4f1570]        # 2f5731a <typeinfo name for GameCore::Player::Congress+0x11a>
    0x2a65daa: lea    rdi,[rsp+0x10]
    0x2a65daf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65db4: lea    rdi,[rbx+0x170]
    0x2a65dbb: lea    rsi,[rsp+0x10]
    0x2a65dc0: mov    QWORD PTR [rsp+0x60],rdi
    0x2a65dc5: mov    rdx,r15
    0x2a65dc8: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65dcd: lea    rdi,[rsp+0x10]
    0x2a65dd2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65dd7: lea    rsi,[rip+0x4f155a]        # 2f57338 <typeinfo name for GameCore::Player::Congress+0x138>
    0x2a65dde: lea    rdi,[rsp+0x10]
    0x2a65de3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65de8: lea    rdi,[rbx+0x198]
    0x2a65def: lea    rsi,[rsp+0x10]
    0x2a65df4: mov    QWORD PTR [rsp+0x58],rdi
    0x2a65df9: mov    rdx,r15
    0x2a65dfc: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e01: lea    rdi,[rsp+0x10]
    0x2a65e06: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e0b: lea    rsi,[rip+0x4f1540]        # 2f57352 <typeinfo name for GameCore::Player::Congress+0x152>
    0x2a65e12: lea    rdi,[rsp+0x10]
    0x2a65e17: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e1c: lea    rdi,[rbx+0x1c0]
    0x2a65e23: lea    rsi,[rsp+0x10]
    0x2a65e28: mov    QWORD PTR [rsp+0x50],rdi
    0x2a65e2d: mov    rdx,r15
    0x2a65e30: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e35: lea    rdi,[rsp+0x10]
    0x2a65e3a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e3f: lea    rsi,[rip+0x4f1528]        # 2f5736e <typeinfo name for GameCore::Player::Congress+0x16e>
    0x2a65e46: lea    rdi,[rsp+0x10]
    0x2a65e4b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e50: lea    rdi,[rbx+0x1e8]
    0x2a65e57: lea    rsi,[rsp+0x10]
    0x2a65e5c: mov    QWORD PTR [rsp+0x48],rdi
    0x2a65e61: mov    rdx,r15
    0x2a65e64: call   1e0c290 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65e69: lea    rdi,[rsp+0x10]
    0x2a65e6e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65e73: lea    rsi,[rip+0x4f1511]        # 2f5738b <typeinfo name for GameCore::Player::Congress+0x18b>
    0x2a65e7a: lea    rdi,[rsp+0x10]
    0x2a65e7f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65e84: lea    rdi,[rbx+0x210]
    0x2a65e8b: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65e93: lea    rsi,[rsp+0x10]
    0x2a65e98: lea    rcx,[rsp+0xc]
    0x2a65e9d: xor    r8d,r8d
    0x2a65ea0: mov    QWORD PTR [rsp+0x40],rdi
    0x2a65ea5: mov    rdx,r15
    0x2a65ea8: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65ead: lea    rdi,[rsp+0x10]
    0x2a65eb2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65eb7: lea    rsi,[rip+0x4f14ed]        # 2f573ab <typeinfo name for GameCore::Player::Congress+0x1ab>
    0x2a65ebe: lea    rdi,[rsp+0x10]
    0x2a65ec3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65ec8: lea    rdi,[rbx+0x228]
    0x2a65ecf: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65ed7: lea    rsi,[rsp+0x10]
    0x2a65edc: lea    rcx,[rsp+0xc]
    0x2a65ee1: xor    r8d,r8d
    0x2a65ee4: mov    QWORD PTR [rsp+0x38],rdi
    0x2a65ee9: mov    rdx,r15
    0x2a65eec: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65ef1: lea    rdi,[rsp+0x10]
    0x2a65ef6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65efb: lea    rsi,[rip+0x4f14c9]        # 2f573cb <typeinfo name for GameCore::Player::Congress+0x1cb>
    0x2a65f02: lea    rdi,[rsp+0x10]
    0x2a65f07: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f0c: lea    rdi,[rbx+0x240]
    0x2a65f13: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65f1b: lea    rsi,[rsp+0x10]
    0x2a65f20: lea    rcx,[rsp+0xc]
    0x2a65f25: xor    r8d,r8d
    0x2a65f28: mov    QWORD PTR [rsp+0x30],rdi
    0x2a65f2d: mov    rdx,r15
    0x2a65f30: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65f35: lea    rdi,[rsp+0x10]
    0x2a65f3a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65f3f: lea    rsi,[rip+0x4f14a1]        # 2f573e7 <typeinfo name for GameCore::Player::Congress+0x1e7>
    0x2a65f46: lea    rdi,[rsp+0x10]
    0x2a65f4b: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f50: lea    rbp,[rbx+0x258]
    0x2a65f57: mov    DWORD PTR [rsp+0xc],0x0
    0x2a65f5f: lea    rsi,[rsp+0x10]
    0x2a65f64: lea    rcx,[rsp+0xc]
    0x2a65f69: xor    r8d,r8d
    0x2a65f6c: mov    rdi,rbp
    0x2a65f6f: mov    rdx,r15
    0x2a65f72: call   1e7e850 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x2a65f77: lea    rdi,[rsp+0x10]
    0x2a65f7c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65f81: lea    rsi,[rip+0x4f1472]        # 2f573fa <typeinfo name for GameCore::Player::Congress+0x1fa>
    0x2a65f88: lea    rdi,[rsp+0x10]
    0x2a65f8d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65f92: lea    r14,[rbx+0x270]
    0x2a65f99: lea    rsi,[rsp+0x10]
    0x2a65f9e: mov    rdi,r14
    0x2a65fa1: mov    rdx,r15
    0x2a65fa4: call   1f05f10 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65fa9: lea    rdi,[rsp+0x10]
    0x2a65fae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65fb3: lea    rsi,[rip+0x4f145b]        # 2f57415 <typeinfo name for GameCore::Player::Congress+0x215>
    0x2a65fba: lea    rdi,[rsp+0x10]
    0x2a65fbf: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65fc4: lea    r12,[rbx+0x2a0]
    0x2a65fcb: lea    rsi,[rsp+0x10]
    0x2a65fd0: mov    rdi,r12
    0x2a65fd3: mov    rdx,r15
    0x2a65fd6: call   1ec4e40 <FAutoVariable<bool, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a65fdb: lea    rdi,[rsp+0x10]
    0x2a65fe0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a65fe5: lea    rsi,[rip+0x4f1440]        # 2f5742c <typeinfo name for GameCore::Player::Congress+0x22c>
    0x2a65fec: lea    rdi,[rsp+0x10]
    0x2a65ff1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2a65ff6: lea    r13,[rbx+0x2b8]
    0x2a65ffd: lea    rsi,[rsp+0x10]
    0x2a66002: mov    rdi,r13
    0x2a66005: mov    rdx,r15
    0x2a66008: call   1e5bfe0 <FAutoVariable<int, GameCore::Player::Congress>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2a6600d: lea    rdi,[rsp+0x10]
    0x2a66012: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66017: mov    rax,QWORD PTR [rbx]
    0x2a6601a: mov    rdi,rbx
    0x2a6601d: call   QWORD PTR [rax+0x20]
    0x2a66020: add    rsp,0xa8
    0x2a66027: pop    rbx
    0x2a66028: pop    r12
    0x2a6602a: pop    r13
    0x2a6602c: pop    r14
    0x2a6602e: pop    r15
    0x2a66030: pop    rbp
    0x2a66031: ret
    0x2a66032: mov    QWORD PTR [rsp],rax
    0x2a66036: mov    rdi,r13
    0x2a66039: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6603e: jmp    2a66054
    0x2a66040: mov    QWORD PTR [rsp],rax
    0x2a66044: lea    rdi,[rsp+0x10]
    0x2a66049: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6604e: jmp    2a66054
    0x2a66050: mov    QWORD PTR [rsp],rax
    0x2a66054: mov    rdi,r12
    0x2a66057: call   1ea4410 <FAutoVariable<bool, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6605c: jmp    2a66072
    0x2a6605e: mov    QWORD PTR [rsp],rax
    0x2a66062: lea    rdi,[rsp+0x10]
    0x2a66067: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6606c: jmp    2a66072
    0x2a6606e: mov    QWORD PTR [rsp],rax
    0x2a66072: mov    rdi,r14
    0x2a66075: call   1e87cb0 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6607a: mov    rdi,rbp
    0x2a6607d: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66082: mov    rdi,QWORD PTR [rsp+0x30]
    0x2a66087: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6608c: mov    rdi,QWORD PTR [rsp+0x38]
    0x2a66091: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66096: mov    rdi,QWORD PTR [rsp+0x40]
    0x2a6609b: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660a0: mov    rdi,QWORD PTR [rsp+0x48]
    0x2a660a5: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660aa: mov    rdi,QWORD PTR [rsp+0x50]
    0x2a660af: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660b4: mov    rdi,QWORD PTR [rsp+0x58]
    0x2a660b9: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660be: mov    rdi,QWORD PTR [rsp+0x60]
    0x2a660c3: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660c8: mov    rdi,QWORD PTR [rsp+0x68]
    0x2a660cd: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660d2: mov    rdi,QWORD PTR [rsp+0x70]
    0x2a660d7: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660dc: mov    rdi,QWORD PTR [rsp+0x78]
    0x2a660e1: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660e6: mov    rdi,QWORD PTR [rsp+0x80]
    0x2a660ee: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a660f3: mov    rdi,QWORD PTR [rsp+0x88]
    0x2a660fb: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66100: mov    rdi,QWORD PTR [rsp+0x90]
    0x2a66108: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6610d: mov    rdi,QWORD PTR [rsp+0x98]
    0x2a66115: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6611a: mov    rdi,r15
    0x2a6611d: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a66122: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2a6612a: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a6612f: mov    rdi,rbx
    0x2a66132: call   1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    0x2a66137: mov    rdi,QWORD PTR [rsp]
    0x2a6613b: call   1f76d40 <_Unwind_Resume@plt>
    0x2a66140: mov    QWORD PTR [rsp],rax
    0x2a66144: lea    rdi,[rsp+0x10]
    0x2a66149: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6614e: jmp    2a6607a
    0x2a66153: mov    QWORD PTR [rsp],rax
    0x2a66157: jmp    2a6607a
    0x2a6615c: mov    QWORD PTR [rsp],rax
    0x2a66160: lea    rdi,[rsp+0x10]
    0x2a66165: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6616a: jmp    2a66082
    0x2a6616f: mov    QWORD PTR [rsp],rax
    0x2a66173: jmp    2a66082
    0x2a66178: mov    QWORD PTR [rsp],rax
    0x2a6617c: lea    rdi,[rsp+0x10]
    0x2a66181: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66186: jmp    2a6608c
    0x2a6618b: mov    QWORD PTR [rsp],rax
    0x2a6618f: jmp    2a6608c
    0x2a66194: mov    QWORD PTR [rsp],rax
    0x2a66198: lea    rdi,[rsp+0x10]
    0x2a6619d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661a2: jmp    2a66096
    0x2a661a7: mov    QWORD PTR [rsp],rax
    0x2a661ab: jmp    2a66096
    0x2a661b0: mov    QWORD PTR [rsp],rax
    0x2a661b4: lea    rdi,[rsp+0x10]
    0x2a661b9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661be: jmp    2a660a0
    0x2a661c3: mov    QWORD PTR [rsp],rax
    0x2a661c7: jmp    2a660a0
    0x2a661cc: mov    QWORD PTR [rsp],rax
    0x2a661d0: lea    rdi,[rsp+0x10]
    0x2a661d5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661da: jmp    2a660aa
    0x2a661df: mov    QWORD PTR [rsp],rax
    0x2a661e3: jmp    2a660aa
    0x2a661e8: mov    QWORD PTR [rsp],rax
    0x2a661ec: lea    rdi,[rsp+0x10]
    0x2a661f1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a661f6: jmp    2a660b4
    0x2a661fb: mov    QWORD PTR [rsp],rax
    0x2a661ff: jmp    2a660b4
    0x2a66204: mov    QWORD PTR [rsp],rax
    0x2a66208: lea    rdi,[rsp+0x10]
    0x2a6620d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66212: jmp    2a660be
    0x2a66217: mov    QWORD PTR [rsp],rax
    0x2a6621b: jmp    2a660be
    0x2a66220: mov    QWORD PTR [rsp],rax
    0x2a66224: lea    rdi,[rsp+0x10]
    0x2a66229: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6622e: jmp    2a660c8
    0x2a66233: mov    QWORD PTR [rsp],rax
    0x2a66237: jmp    2a660c8
    0x2a6623c: mov    QWORD PTR [rsp],rax
    0x2a66240: lea    rdi,[rsp+0x10]
    0x2a66245: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6624a: jmp    2a660d2
    0x2a6624f: mov    QWORD PTR [rsp],rax
    0x2a66253: jmp    2a660d2
    0x2a66258: mov    QWORD PTR [rsp],rax
    0x2a6625c: lea    rdi,[rsp+0x10]
    0x2a66261: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66266: jmp    2a660dc
    0x2a6626b: mov    QWORD PTR [rsp],rax
    0x2a6626f: jmp    2a660dc
    0x2a66274: mov    QWORD PTR [rsp],rax
    0x2a66278: lea    rdi,[rsp+0x10]
    0x2a6627d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66282: jmp    2a660e6
    0x2a66287: mov    QWORD PTR [rsp],rax
    0x2a6628b: jmp    2a660e6
    0x2a66290: mov    QWORD PTR [rsp],rax
    0x2a66294: lea    rdi,[rsp+0x10]
    0x2a66299: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a6629e: jmp    2a660f3
    0x2a662a3: mov    QWORD PTR [rsp],rax
    0x2a662a7: jmp    2a660f3
    0x2a662ac: mov    QWORD PTR [rsp],rax
    0x2a662b0: lea    rdi,[rsp+0x10]
    0x2a662b5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662ba: jmp    2a66100
    0x2a662bf: mov    QWORD PTR [rsp],rax
    0x2a662c3: jmp    2a66100
    0x2a662c8: mov    QWORD PTR [rsp],rax
    0x2a662cc: lea    rdi,[rsp+0x10]
    0x2a662d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662d6: jmp    2a6610d
    0x2a662db: mov    QWORD PTR [rsp],rax
    0x2a662df: jmp    2a6610d
    0x2a662e4: mov    QWORD PTR [rsp],rax
    0x2a662e8: lea    rdi,[rsp+0x10]
    0x2a662ed: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a662f2: jmp    2a6611a
    0x2a662f7: mov    QWORD PTR [rsp],rax
    0x2a662fb: jmp    2a6611a
    0x2a66300: mov    QWORD PTR [rsp],rax
    0x2a66304: jmp    2a66122
    0x2a66309: mov    QWORD PTR [rsp],rax
    0x2a6630d: lea    rdi,[rsp+0x10]
    0x2a66312: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a66317: jmp    2a66122
    */
    ::xp2::unimplemented(0x2a65b50);
}

// XP2 pending 0x2a66320
// XP2 pending 0x2a66430
void Player::Destruct() {
    /* XP2 assembly
    0x2a66320: push   rbx
    0x2a66321: mov    rbx,rdi
    0x2a66324: mov    rax,QWORD PTR [rip+0x10b640d]        # 3b1c738 <vtable for GameCore::Player::Congress+0x46368>
    0x2a6632b: add    rax,0x10
    0x2a6632f: mov    QWORD PTR [rbx],rax
    0x2a66332: lea    rdi,[rbx+0x2b8]
    0x2a66339: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6633e: lea    rdi,[rbx+0x2a0]
    0x2a66345: call   1ea4410 <FAutoVariable<bool, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6634a: lea    rdi,[rbx+0x270]
    0x2a66351: call   1e87cb0 <FAutoVariable<eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66356: lea    rdi,[rbx+0x258]
    0x2a6635d: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66362: lea    rdi,[rbx+0x240]
    0x2a66369: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6636e: lea    rdi,[rbx+0x228]
    0x2a66375: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6637a: lea    rdi,[rbx+0x210]
    0x2a66381: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66386: lea    rdi,[rbx+0x1e8]
    0x2a6638d: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a66392: lea    rdi,[rbx+0x1c0]
    0x2a66399: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6639e: lea    rdi,[rbx+0x198]
    0x2a663a5: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663aa: lea    rdi,[rbx+0x170]
    0x2a663b1: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663b6: lea    rdi,[rbx+0x148]
    0x2a663bd: call   1ee56d0 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663c2: lea    rdi,[rbx+0x130]
    0x2a663c9: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663ce: lea    rdi,[rbx+0x118]
    0x2a663d5: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663da: lea    rdi,[rbx+0x100]
    0x2a663e1: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663e6: lea    rdi,[rbx+0xe8]
    0x2a663ed: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663f2: lea    rdi,[rbx+0xd0]
    0x2a663f9: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a663fe: lea    rdi,[rbx+0xb8]
    0x2a66405: call   1f69c30 <FAutoVariable<int, GameCore::Player::Congress>::~FAutoVariable()@plt>
    0x2a6640a: lea    rdi,[rbx+0x20]
    0x2a6640e: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a66413: lea    rdi,[rbx+0x18]
    0x2a66417: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a6641c: mov    rdi,rbx
    0x2a6641f: pop    rbx
    0x2a66420: jmp    1e51380 <GameCore::Player::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x2a66430: push   rbx
    0x2a66431: mov    rbx,rdi
    0x2a66434: call   1f69ce0 <GameCore::Player::Congress::~Congress()@plt>
    0x2a66439: mov    rdi,rbx
    0x2a6643c: pop    rbx
    0x2a6643d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a66320);
}

// XP2 pending 0x2a66f70
::xp2::Type<"AutoVariableString"> Player::toString() const {
    /* XP2 assembly
    0x2a66f70: push   rbp
    0x2a66f71: push   r15
    0x2a66f73: push   r14
    0x2a66f75: push   r13
    0x2a66f77: push   r12
    0x2a66f79: push   rbx
    0x2a66f7a: sub    rsp,0x28
    0x2a66f7e: mov    r15,rsi
    0x2a66f81: mov    r14,rdi
    0x2a66f84: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a66f89: mov    esi,0x200
    0x2a66f8e: mov    rdi,r14
    0x2a66f91: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a66f96: mov    edx,DWORD PTR [r15+0xc8]
    0x2a66f9d: mov    ecx,DWORD PTR [r15+0x110]
    0x2a66fa4: mov    r8d,DWORD PTR [r15+0x128]
    0x2a66fab: mov    r9d,DWORD PTR [r15+0x220]
    0x2a66fb2: mov    r10d,DWORD PTR [r15+0x238]
    0x2a66fb9: mov    ebx,DWORD PTR [r15+0x250]
    0x2a66fc0: mov    ebp,DWORD PTR [r15+0x268]
    0x2a66fc7: sub    rsp,0x8
    0x2a66fcb: lea    rsi,[rip+0x4f0721]        # 2f576f3 <typeinfo name for GameCore::Player::Congress+0x4f3>
    0x2a66fd2: mov    eax,0x0
    0x2a66fd7: mov    rdi,r14
    0x2a66fda: push   rbp
    0x2a66fdb: push   rbx
    0x2a66fdc: push   r10
    0x2a66fde: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a66fe3: add    rsp,0x20
    0x2a66fe7: lea    rsi,[r15+0x158]
    0x2a66fee: mov    rdi,r14
    0x2a66ff1: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a66ff6: lea    rsi,[r15+0x180]
    0x2a66ffd: mov    rdi,r14
    0x2a67000: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67005: lea    rsi,[r15+0x1a8]
    0x2a6700c: mov    rdi,r14
    0x2a6700f: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67014: lea    rsi,[r15+0x1d0]
    0x2a6701b: mov    rdi,r14
    0x2a6701e: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67023: lea    rsi,[r15+0x1f8]
    0x2a6702a: mov    rdi,r14
    0x2a6702d: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a67032: lea    rsi,[rip+0x4f0792]        # 2f577cb <typeinfo name for GameCore::Player::Congress+0x5cb>
    0x2a67039: mov    rdi,r14
    0x2a6703c: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a67041: add    r15,0x280
    0x2a67048: mov    rdi,r15
    0x2a6704b: call   1eedae0 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::begin() const@plt>
    0x2a67050: mov    rbx,rax
    0x2a67053: mov    rdi,r15
    0x2a67056: call   1f46980 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::end() const@plt>
    0x2a6705b: cmp    rbx,rax
    0x2a6705e: je     2a670d7
    0x2a67060: lea    r12,[rsp+0x8]
    0x2a67065: lea    r13,[rip+0x509042]        # 2f700ae <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2fe>
    0x2a6706c: lea    rbp,[rip+0x39d0da]        # 2e0414d <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5ad>
    0x2a67073: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2a67080: mov    rdi,r15
    0x2a67083: call   1eedae0 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::begin() const@plt>
    0x2a67088: cmp    rbx,rax
    0x2a6708b: je     2a67098
    0x2a6708d: mov    rdi,r14
    0x2a67090: mov    rsi,rbp
    0x2a67093: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a67098: mov    rdi,r12
    0x2a6709b: mov    rsi,rbx
    0x2a6709e: call   1fa4420 <GameCore::Player::ResolutionEffectRefund::toString() const@plt>
    0x2a670a3: mov    rdi,r12
    0x2a670a6: call   1f1d630 <eastl::basic_string<char, eastl::allocator>::c_str() const@plt>
    0x2a670ab: mov    rcx,rax
    0x2a670ae: xor    eax,eax
    0x2a670b0: mov    rdi,r14
    0x2a670b3: mov    rsi,r13
    0x2a670b6: mov    rdx,rcx
    0x2a670b9: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2a670be: mov    rdi,r12
    0x2a670c1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a670c6: add    rbx,0xc
    0x2a670ca: mov    rdi,r15
    0x2a670cd: call   1f46980 <eastl::vector<GameCore::Player::ResolutionEffectRefund, eastl::allocator>::end() const@plt>
    0x2a670d2: cmp    rbx,rax
    0x2a670d5: jne    2a67080
    0x2a670d7: lea    rsi,[rip+0x42ecdc]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2a670de: mov    rdi,r14
    0x2a670e1: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x2a670e6: mov    rax,r14
    0x2a670e9: add    rsp,0x28
    0x2a670ed: pop    rbx
    0x2a670ee: pop    r12
    0x2a670f0: pop    r13
    0x2a670f2: pop    r14
    0x2a670f4: pop    r15
    0x2a670f6: pop    rbp
    0x2a670f7: ret
    0x2a670f8: jmp    2a6710b
    0x2a670fa: jmp    2a6710b
    0x2a670fc: mov    rbx,rax
    0x2a670ff: lea    rdi,[rsp+0x8]
    0x2a67104: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a67109: jmp    2a6710e
    0x2a6710b: mov    rbx,rax
    0x2a6710e: mov    rdi,r14
    0x2a67111: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a67116: mov    rdi,rbx
    0x2a67119: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a66f70);
}

} // namespace c6::congress
