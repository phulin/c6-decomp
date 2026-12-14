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
#include "c6/world_turn.hpp"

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

#if 0 // XP2 scaffold
// GameCore::Congress::Discussion
// XP2 pending 0x2c4f630
c6::congress::Discussion::~Discussion() {
    /* XP2 assembly
    0x2c4f630: mov    rax,QWORD PTR [rip+0xec8321]        # 3b17958 <vtable for GameCore::Congress::Discussion+0x302c0>
    0x2c4f637: add    rax,0x10
    0x2c4f63b: mov    QWORD PTR [rdi],rax
    0x2c4f63e: add    rdi,0x118
    0x2c4f645: jmp    1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2c4f630";
}
// XP2 pending 0x2c4e4d0
void c6::congress::Discussion::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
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
    throw "TODO: reconstruct 0x2c4e4d0";
}
// XP2 pending 0x2c4fec0
void c6::congress::Discussion::LogOptionsChosen(GameCore::Interfaces::ILogFile1 *, GameCore::PlayerTypes, int, int) {
    /* XP2 assembly
    0x2c4fec0: ret
    */
    throw "TODO: reconstruct 0x2c4fec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Manager
// XP2 pending 0x2c49d80
GameCore::Congress::Manager * c6::congress::Manager::CreateComponent() {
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
    throw "TODO: reconstruct 0x2c49d80";
}
// XP2 pending 0x2c4a260
c6::congress::Manager::~Manager() {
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
    throw "TODO: reconstruct 0x2c4a260";
}
// XP2 pending 0x2c4a310
c6::congress::Manager::~Manager() {
    /* XP2 assembly
    0x2c4a310: push   rbx
    0x2c4a311: mov    rbx,rdi
    0x2c4a314: call   1e69f40 <GameCore::Congress::Manager::~Manager()@plt>
    0x2c4a319: mov    rdi,rbx
    0x2c4a31c: pop    rbx
    0x2c4a31d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2c4a310";
}
// XP2 pending 0x2c4d580
void c6::congress::Manager::GetPossibleResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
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
    throw "TODO: reconstruct 0x2c4d580";
}
// XP2 pending 0x2c4d630
void c6::congress::Manager::GetPossibleResolutionTargetsForUI<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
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
    throw "TODO: reconstruct 0x2c4d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Policy
// XP2 pending 0x2c4ff30
c6::congress::Policy::Policy(const GameCore::Congress::Policy &) {
    /* XP2 assembly
    0x2c4ff30: mov    rax,QWORD PTR [rip+0xebf059]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c4ff37: add    rax,0x10
    0x2c4ff3b: mov    QWORD PTR [rdi],rax
    0x2c4ff3e: add    rdi,0x8
    0x2c4ff42: add    rsi,0x8
    0x2c4ff46: mov    edx,0x10c
    0x2c4ff4b: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2c4ff30";
}
// XP2 pending 0x2c50a50
c6::congress::Policy::Policy(GameCore::Congress::Policy &&) {
    /* XP2 assembly
    0x2c50a50: mov    rax,QWORD PTR [rip+0xebe539]        # 3b0ef90 <vtable for GameCore::Congress::Policy+0x27940>
    0x2c50a57: add    rax,0x10
    0x2c50a5b: mov    QWORD PTR [rdi],rax
    0x2c50a5e: add    rdi,0x8
    0x2c50a62: add    rsi,0x8
    0x2c50a66: mov    edx,0x10c
    0x2c50a6b: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x2c50a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::Resolution
// XP2 pending 0x2c4f4c0
c6::congress::Resolution::~Resolution() {
    /* XP2 assembly
    0x2c4f4c0: add    rdi,0x208
    0x2c4f4c7: jmp    1f44090 <std::__1::shared_ptr<GameCore::Congress::ResolutionTarget>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2c4f4c0";
}
// XP2 pending 0x2c50ec0
GameCore::Congress::Resolution & c6::congress::Resolution::operator=(const GameCore::Congress::Resolution &) {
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
    throw "TODO: reconstruct 0x2c50ec0";
}
// XP2 pending 0x2c542a0
GameCore::Congress::Resolution & c6::congress::Resolution::operator=(GameCore::Congress::Resolution &&) {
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
    throw "TODO: reconstruct 0x2c542a0";
}
// XP2 pending 0x2c56780
void c6::congress::Resolution::LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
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
    throw "TODO: reconstruct 0x2c56780";
}
// XP2 pending 0x2c56820
void c6::congress::Resolution::LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes) {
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
    throw "TODO: reconstruct 0x2c56820";
}
// XP2 pending 0x2c568c0
void c6::congress::Resolution::LogOptionsChosen(GameCore::PlayerTypes player, int option, int target) {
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
    throw "TODO: reconstruct 0x2c568c0";
}
// XP2 pending 0x280cdc0
String::Basic c6::congress::Resolution::GetTargetStringForUI() const {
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
    throw "TODO: reconstruct 0x280cdc0";
}
// XP2 pending 0x2c58440
void c6::congress::Resolution::GetResolutionTargetsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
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
    throw "TODO: reconstruct 0x2c58440";
}
// XP2 pending 0x2c58460
void c6::congress::Resolution::GetChosenTargetsForUI(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c58460: mov    rdi,QWORD PTR [rdi+0x208]
    0x2c58467: mov    rax,QWORD PTR [rdi]
    0x2c5846a: mov    rax,QWORD PTR [rax+0x150]
    0x2c58471: jmp    rax
    */
    throw "TODO: reconstruct 0x2c58460";
}
// XP2 pending 0x2c58420
void c6::congress::Resolution::GetResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes player, c6::congress::Resolution::PossibleResolutionVector<String::BasicT<String::BasicStringAlloc, ASCII> > & output) const {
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
    throw "TODO: reconstruct 0x2c58420";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionBuildingTarget
// XP2 pending 0x2c5f560
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f560: push   rbx
    0x2c5f561: mov    rbx,rdi
    0x2c5f564: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f569: mov    rax,QWORD PTR [rip+0xebe0a8]        # 3b1d618 <vtable for GameCore::Congress::ResolutionBuildingTarget+0x34470>
    0x2c5f570: add    rax,0x10
    0x2c5f574: mov    QWORD PTR [rbx],rax
    0x2c5f577: add    rbx,0x110
    0x2c5f57e: mov    rdi,rbx
    0x2c5f581: pop    rbx
    0x2c5f582: jmp    1eaf510 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f560";
}
// XP2 pending 0x2c63aa0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63aa0: mov    rax,QWORD PTR [rip+0xeb9b71]        # 3b1d618 <vtable for GameCore::Congress::ResolutionBuildingTarget+0x34470>
    0x2c63aa7: add    rax,0x10
    0x2c63aab: mov    QWORD PTR [rdi],rax
    0x2c63aae: add    rdi,0x110
    0x2c63ab5: jmp    1f41cd0 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63aa0";
}
// XP2 pending 0x2c5de80
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5de80: push   r14
    0x2c5de82: push   rbx
    0x2c5de83: push   rax
    0x2c5de84: mov    rbx,rsi
    0x2c5de87: mov    r14,rdi
    0x2c5de8a: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5de8f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5de92: mov    rdi,rax
    0x2c5de95: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x2c5de9a: test   rax,rax
    0x2c5de9d: je     2c5deb4
    0x2c5de9f: mov    rdi,rax
    0x2c5dea2: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5dea7: mov    rdi,r14
    0x2c5deaa: mov    rsi,rax
    0x2c5dead: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5deb2: jmp    2c5debc
    0x2c5deb4: mov    rdi,r14
    0x2c5deb7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5debc: mov    rax,r14
    0x2c5debf: add    rsp,0x8
    0x2c5dec3: pop    rbx
    0x2c5dec4: pop    r14
    0x2c5dec6: ret
    */
    throw "TODO: reconstruct 0x2c5de80";
}
// XP2 pending 0x2c5dfe0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5dfe0: push   rbp
    0x2c5dfe1: push   r15
    0x2c5dfe3: push   r14
    0x2c5dfe5: push   r13
    0x2c5dfe7: push   r12
    0x2c5dfe9: push   rbx
    0x2c5dfea: push   rax
    0x2c5dfeb: mov    r14,rdx
    0x2c5dfee: mov    ebp,esi
    0x2c5dff0: mov    rbx,rdi
    0x2c5dff3: mov    rdi,r14
    0x2c5dff6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5dffb: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e000: mov    r15,rax
    0x2c5e003: add    rbx,0x110
    0x2c5e00a: movsxd rsi,ebp
    0x2c5e00d: mov    rdi,rbx
    0x2c5e010: call   1f53e10 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e015: mov    rbp,rax
    0x2c5e018: mov    rdi,rbp
    0x2c5e01b: call   1f28270 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e020: mov    rbx,rax
    0x2c5e023: mov    rdi,rbp
    0x2c5e026: call   1e3f9c0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e02b: mov    r12,rax
    0x2c5e02e: cmp    rbx,r12
    0x2c5e031: je     2c5e07e
    0x2c5e033: mov    r13,rsp
    0x2c5e036: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e040: mov    esi,DWORD PTR [rbx]
    0x2c5e042: mov    rdi,r15
    0x2c5e045: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e04a: test   rax,rax
    0x2c5e04d: je     2c5e075
    0x2c5e04f: mov    rdi,rax
    0x2c5e052: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x2c5e057: mov    rdi,r13
    0x2c5e05a: mov    rsi,rax
    0x2c5e05d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e062: mov    rdi,r14
    0x2c5e065: mov    rsi,r13
    0x2c5e068: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e06d: mov    rdi,r13
    0x2c5e070: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e075: add    rbx,0x4
    0x2c5e079: cmp    r12,rbx
    0x2c5e07c: jne    2c5e040
    0x2c5e07e: add    rsp,0x8
    0x2c5e082: pop    rbx
    0x2c5e083: pop    r12
    0x2c5e085: pop    r13
    0x2c5e087: pop    r14
    0x2c5e089: pop    r15
    0x2c5e08b: pop    rbp
    0x2c5e08c: ret
    0x2c5e08d: mov    rbx,rax
    0x2c5e090: mov    rdi,rsp
    0x2c5e093: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e098: mov    rdi,rbx
    0x2c5e09b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5dfe0";
}
// XP2 pending 0x2c5e0a0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5e0a0: push   rbp
    0x2c5e0a1: push   r15
    0x2c5e0a3: push   r14
    0x2c5e0a5: push   r13
    0x2c5e0a7: push   r12
    0x2c5e0a9: push   rbx
    0x2c5e0aa: push   rax
    0x2c5e0ab: mov    r14,rdx
    0x2c5e0ae: mov    ebp,esi
    0x2c5e0b0: mov    rbx,rdi
    0x2c5e0b3: mov    rdi,r14
    0x2c5e0b6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e0bb: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e0c0: mov    r15,rax
    0x2c5e0c3: add    rbx,0x110
    0x2c5e0ca: movsxd rsi,ebp
    0x2c5e0cd: mov    rdi,rbx
    0x2c5e0d0: call   1f53e10 <Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e0d5: mov    rbp,rax
    0x2c5e0d8: mov    rdi,rbp
    0x2c5e0db: call   1f28270 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e0e0: mov    rbx,rax
    0x2c5e0e3: mov    rdi,rbp
    0x2c5e0e6: call   1e3f9c0 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e0eb: mov    r12,rax
    0x2c5e0ee: cmp    rbx,r12
    0x2c5e0f1: je     2c5e13e
    0x2c5e0f3: mov    r13,rsp
    0x2c5e0f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e100: mov    esi,DWORD PTR [rbx]
    0x2c5e102: mov    rdi,r15
    0x2c5e105: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e10a: test   rax,rax
    0x2c5e10d: je     2c5e135
    0x2c5e10f: mov    rdi,rax
    0x2c5e112: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5e117: mov    rdi,r13
    0x2c5e11a: mov    rsi,rax
    0x2c5e11d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e122: mov    rdi,r14
    0x2c5e125: mov    rsi,r13
    0x2c5e128: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e12d: mov    rdi,r13
    0x2c5e130: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e135: add    rbx,0x4
    0x2c5e139: cmp    r12,rbx
    0x2c5e13c: jne    2c5e100
    0x2c5e13e: add    rsp,0x8
    0x2c5e142: pop    rbx
    0x2c5e143: pop    r12
    0x2c5e145: pop    r13
    0x2c5e147: pop    r14
    0x2c5e149: pop    r15
    0x2c5e14b: pop    rbp
    0x2c5e14c: ret
    0x2c5e14d: mov    rbx,rax
    0x2c5e150: mov    rdi,rsp
    0x2c5e153: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e158: mov    rdi,rbx
    0x2c5e15b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5e0a0";
}
// XP2 pending 0x2c5e310
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5e310: push   r15
    0x2c5e312: push   r14
    0x2c5e314: push   r13
    0x2c5e316: push   r12
    0x2c5e318: push   rbx
    0x2c5e319: mov    r14,rsi
    0x2c5e31c: mov    r12,rdi
    0x2c5e31f: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e324: mov    r15,rax
    0x2c5e327: add    r12,0xc
    0x2c5e32b: mov    rdi,r12
    0x2c5e32e: call   1eb6080 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::size() const@plt>
    0x2c5e333: test   eax,eax
    0x2c5e335: je     2c5e3b6
    0x2c5e337: xor    ebx,ebx
    0x2c5e339: nop    DWORD PTR [rax+0x0]
    0x2c5e340: mov    rdi,r12
    0x2c5e343: mov    rsi,rbx
    0x2c5e346: call   1f32570 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e34b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5e34e: je     2c5e390
    0x2c5e350: mov    rdi,r12
    0x2c5e353: mov    rsi,rbx
    0x2c5e356: call   1f32570 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e35b: mov    esi,DWORD PTR [rax]
    0x2c5e35d: mov    rdi,r15
    0x2c5e360: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x2c5e365: test   rax,rax
    0x2c5e368: je     2c5e390
    0x2c5e36a: mov    rdi,rax
    0x2c5e36d: call   1eb5010 <GameCore::Definition::Building::GetName() const@plt>
    0x2c5e372: mov    r13,rax
    0x2c5e375: mov    rdi,r14
    0x2c5e378: mov    rsi,rbx
    0x2c5e37b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5e380: mov    rdi,rax
    0x2c5e383: mov    rsi,r13
    0x2c5e386: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5e38b: jmp    2c5e3a3
    0x2c5e38d: nop    DWORD PTR [rax]
    0x2c5e390: mov    rdi,r14
    0x2c5e393: mov    rsi,rbx
    0x2c5e396: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5e39b: mov    rdi,rax
    0x2c5e39e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5e3a3: add    rbx,0x1
    0x2c5e3a7: mov    rdi,r12
    0x2c5e3aa: call   1eb6080 <Types::StaticArray<GameCore::BuildingTypes, 64ul>::size() const@plt>
    0x2c5e3af: mov    eax,eax
    0x2c5e3b1: cmp    rbx,rax
    0x2c5e3b4: jb     2c5e340
    0x2c5e3b6: pop    rbx
    0x2c5e3b7: pop    r12
    0x2c5e3b9: pop    r13
    0x2c5e3bb: pop    r14
    0x2c5e3bd: pop    r15
    0x2c5e3bf: ret
    */
    throw "TODO: reconstruct 0x2c5e310";
}
// XP2 pending 0x2c5e430
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5e430: push   rbp
    0x2c5e431: push   r14
    0x2c5e433: push   rbx
    0x2c5e434: sub    rsp,0x10
    0x2c5e438: mov    rbx,rsi
    0x2c5e43b: mov    r14,rdi
    0x2c5e43e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5e446: lea    rsi,[rsp+0xc]
    0x2c5e44b: mov    rdi,rbx
    0x2c5e44e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5e453: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5e457: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e45c: mov    rdi,rbx
    0x2c5e45f: mov    esi,ebp
    0x2c5e461: mov    rdx,rax
    0x2c5e464: call   1e5d6a0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x2c5e469: lea    rsi,[r14+0x110]
    0x2c5e470: mov    rdi,rbx
    0x2c5e473: call   1fb4170 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5e478: lea    rsi,[r14+0xc]
    0x2c5e47c: mov    rdi,rbx
    0x2c5e47f: call   1e82540 <Serialization::OStream& Serialization::operator<< <GameCore::BuildingTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul> const&)@plt>
    0x2c5e484: mov    rax,rbx
    0x2c5e487: add    rsp,0x10
    0x2c5e48b: pop    rbx
    0x2c5e48c: pop    r14
    0x2c5e48e: pop    rbp
    0x2c5e48f: ret
    */
    throw "TODO: reconstruct 0x2c5e430";
}
// XP2 pending 0x2c5e490
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5e490: push   r14
    0x2c5e492: push   rbx
    0x2c5e493: sub    rsp,0x18
    0x2c5e497: mov    r14,rsi
    0x2c5e49a: mov    rbx,rdi
    0x2c5e49d: lea    rsi,[rsp+0xc]
    0x2c5e4a2: mov    rdi,r14
    0x2c5e4a5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5e4aa: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x2c5e4af: mov    rdi,r14
    0x2c5e4b2: mov    rsi,rax
    0x2c5e4b5: call   1ed4500 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building> const&)@plt>
    0x2c5e4ba: mov    DWORD PTR [rbx+0x8],eax
    0x2c5e4bd: lea    rsi,[rbx+0x110]
    0x2c5e4c4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5e4c8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5e4d0: lea    rcx,[rsp+0x14]
    0x2c5e4d5: mov    rdi,r14
    0x2c5e4d8: mov    r8,rsi
    0x2c5e4db: call   1efe910 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5e4e0: add    rbx,0xc
    0x2c5e4e4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5e4e8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5e4f0: lea    rcx,[rsp+0x10]
    0x2c5e4f5: mov    rdi,r14
    0x2c5e4f8: mov    rsi,rbx
    0x2c5e4fb: mov    r8,rbx
    0x2c5e4fe: call   1fae4a0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::BuildingTypes, 64ul>, Types::StaticArray<GameCore::BuildingTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::BuildingTypes, 64ul>&)@plt>
    0x2c5e503: mov    rax,r14
    0x2c5e506: add    rsp,0x18
    0x2c5e50a: pop    rbx
    0x2c5e50b: pop    r14
    0x2c5e50d: ret
    */
    throw "TODO: reconstruct 0x2c5e490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionDistrictTarget
// XP2 pending 0x2c5f3b0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f3b0: push   rbx
    0x2c5f3b1: mov    rbx,rdi
    0x2c5f3b4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f3b9: mov    rax,QWORD PTR [rip+0xeaaa98]        # 3b09e58 <vtable for GameCore::Congress::ResolutionDistrictTarget+0x21b50>
    0x2c5f3c0: add    rax,0x10
    0x2c5f3c4: mov    QWORD PTR [rbx],rax
    0x2c5f3c7: add    rbx,0x110
    0x2c5f3ce: mov    rdi,rbx
    0x2c5f3d1: pop    rbx
    0x2c5f3d2: jmp    1e6c990 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f3b0";
}
// XP2 pending 0x2c62f60
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c62f60: mov    rax,QWORD PTR [rip+0xea6ef1]        # 3b09e58 <vtable for GameCore::Congress::ResolutionDistrictTarget+0x21b50>
    0x2c62f67: add    rax,0x10
    0x2c62f6b: mov    QWORD PTR [rdi],rax
    0x2c62f6e: add    rdi,0x110
    0x2c62f75: jmp    1e07e20 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c62f60";
}
// XP2 pending 0x2c5a010
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5a010: push   r14
    0x2c5a012: push   rbx
    0x2c5a013: push   rax
    0x2c5a014: mov    rbx,rsi
    0x2c5a017: mov    r14,rdi
    0x2c5a01a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a01f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5a022: mov    rdi,rax
    0x2c5a025: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x2c5a02a: test   rax,rax
    0x2c5a02d: je     2c5a044
    0x2c5a02f: mov    rdi,rax
    0x2c5a032: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a037: mov    rdi,r14
    0x2c5a03a: mov    rsi,rax
    0x2c5a03d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a042: jmp    2c5a04c
    0x2c5a044: mov    rdi,r14
    0x2c5a047: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5a04c: mov    rax,r14
    0x2c5a04f: add    rsp,0x8
    0x2c5a053: pop    rbx
    0x2c5a054: pop    r14
    0x2c5a056: ret
    */
    throw "TODO: reconstruct 0x2c5a010";
}
// XP2 pending 0x2c5a170
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5a170: push   rbp
    0x2c5a171: push   r15
    0x2c5a173: push   r14
    0x2c5a175: push   r13
    0x2c5a177: push   r12
    0x2c5a179: push   rbx
    0x2c5a17a: push   rax
    0x2c5a17b: mov    r14,rdx
    0x2c5a17e: mov    ebp,esi
    0x2c5a180: mov    rbx,rdi
    0x2c5a183: mov    rdi,r14
    0x2c5a186: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a18b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a190: mov    r15,rax
    0x2c5a193: add    rbx,0x110
    0x2c5a19a: movsxd rsi,ebp
    0x2c5a19d: mov    rdi,rbx
    0x2c5a1a0: call   1ed4cd0 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a1a5: mov    rbp,rax
    0x2c5a1a8: mov    rdi,rbp
    0x2c5a1ab: call   1ee5140 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a1b0: mov    rbx,rax
    0x2c5a1b3: mov    rdi,rbp
    0x2c5a1b6: call   1eed670 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a1bb: mov    r12,rax
    0x2c5a1be: cmp    rbx,r12
    0x2c5a1c1: je     2c5a20e
    0x2c5a1c3: mov    r13,rsp
    0x2c5a1c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a1d0: mov    esi,DWORD PTR [rbx]
    0x2c5a1d2: mov    rdi,r15
    0x2c5a1d5: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a1da: test   rax,rax
    0x2c5a1dd: je     2c5a205
    0x2c5a1df: mov    rdi,rax
    0x2c5a1e2: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x2c5a1e7: mov    rdi,r13
    0x2c5a1ea: mov    rsi,rax
    0x2c5a1ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a1f2: mov    rdi,r14
    0x2c5a1f5: mov    rsi,r13
    0x2c5a1f8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a1fd: mov    rdi,r13
    0x2c5a200: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a205: add    rbx,0x4
    0x2c5a209: cmp    r12,rbx
    0x2c5a20c: jne    2c5a1d0
    0x2c5a20e: add    rsp,0x8
    0x2c5a212: pop    rbx
    0x2c5a213: pop    r12
    0x2c5a215: pop    r13
    0x2c5a217: pop    r14
    0x2c5a219: pop    r15
    0x2c5a21b: pop    rbp
    0x2c5a21c: ret
    0x2c5a21d: mov    rbx,rax
    0x2c5a220: mov    rdi,rsp
    0x2c5a223: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a228: mov    rdi,rbx
    0x2c5a22b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5a170";
}
// XP2 pending 0x2c5a230
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5a230: push   rbp
    0x2c5a231: push   r15
    0x2c5a233: push   r14
    0x2c5a235: push   r13
    0x2c5a237: push   r12
    0x2c5a239: push   rbx
    0x2c5a23a: push   rax
    0x2c5a23b: mov    r14,rdx
    0x2c5a23e: mov    ebp,esi
    0x2c5a240: mov    rbx,rdi
    0x2c5a243: mov    rdi,r14
    0x2c5a246: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a24b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a250: mov    r15,rax
    0x2c5a253: add    rbx,0x110
    0x2c5a25a: movsxd rsi,ebp
    0x2c5a25d: mov    rdi,rbx
    0x2c5a260: call   1ed4cd0 <Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a265: mov    rbp,rax
    0x2c5a268: mov    rdi,rbp
    0x2c5a26b: call   1ee5140 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a270: mov    rbx,rax
    0x2c5a273: mov    rdi,rbp
    0x2c5a276: call   1eed670 <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a27b: mov    r12,rax
    0x2c5a27e: cmp    rbx,r12
    0x2c5a281: je     2c5a2ce
    0x2c5a283: mov    r13,rsp
    0x2c5a286: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a290: mov    esi,DWORD PTR [rbx]
    0x2c5a292: mov    rdi,r15
    0x2c5a295: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a29a: test   rax,rax
    0x2c5a29d: je     2c5a2c5
    0x2c5a29f: mov    rdi,rax
    0x2c5a2a2: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a2a7: mov    rdi,r13
    0x2c5a2aa: mov    rsi,rax
    0x2c5a2ad: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a2b2: mov    rdi,r14
    0x2c5a2b5: mov    rsi,r13
    0x2c5a2b8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a2bd: mov    rdi,r13
    0x2c5a2c0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a2c5: add    rbx,0x4
    0x2c5a2c9: cmp    r12,rbx
    0x2c5a2cc: jne    2c5a290
    0x2c5a2ce: add    rsp,0x8
    0x2c5a2d2: pop    rbx
    0x2c5a2d3: pop    r12
    0x2c5a2d5: pop    r13
    0x2c5a2d7: pop    r14
    0x2c5a2d9: pop    r15
    0x2c5a2db: pop    rbp
    0x2c5a2dc: ret
    0x2c5a2dd: mov    rbx,rax
    0x2c5a2e0: mov    rdi,rsp
    0x2c5a2e3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a2e8: mov    rdi,rbx
    0x2c5a2eb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5a230";
}
// XP2 pending 0x2c5a4a0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5a4a0: push   r15
    0x2c5a4a2: push   r14
    0x2c5a4a4: push   r13
    0x2c5a4a6: push   r12
    0x2c5a4a8: push   rbx
    0x2c5a4a9: mov    r14,rsi
    0x2c5a4ac: mov    r12,rdi
    0x2c5a4af: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a4b4: mov    r15,rax
    0x2c5a4b7: add    r12,0xc
    0x2c5a4bb: mov    rdi,r12
    0x2c5a4be: call   1f401f0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::size() const@plt>
    0x2c5a4c3: test   eax,eax
    0x2c5a4c5: je     2c5a546
    0x2c5a4c7: xor    ebx,ebx
    0x2c5a4c9: nop    DWORD PTR [rax+0x0]
    0x2c5a4d0: mov    rdi,r12
    0x2c5a4d3: mov    rsi,rbx
    0x2c5a4d6: call   1f242a0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a4db: cmp    DWORD PTR [rax],0xffffffff
    0x2c5a4de: je     2c5a520
    0x2c5a4e0: mov    rdi,r12
    0x2c5a4e3: mov    rsi,rbx
    0x2c5a4e6: call   1f242a0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a4eb: mov    esi,DWORD PTR [rax]
    0x2c5a4ed: mov    rdi,r15
    0x2c5a4f0: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x2c5a4f5: test   rax,rax
    0x2c5a4f8: je     2c5a520
    0x2c5a4fa: mov    rdi,rax
    0x2c5a4fd: call   1f635d0 <GameCore::Definition::District::GetName() const@plt>
    0x2c5a502: mov    r13,rax
    0x2c5a505: mov    rdi,r14
    0x2c5a508: mov    rsi,rbx
    0x2c5a50b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5a510: mov    rdi,rax
    0x2c5a513: mov    rsi,r13
    0x2c5a516: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5a51b: jmp    2c5a533
    0x2c5a51d: nop    DWORD PTR [rax]
    0x2c5a520: mov    rdi,r14
    0x2c5a523: mov    rsi,rbx
    0x2c5a526: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5a52b: mov    rdi,rax
    0x2c5a52e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5a533: add    rbx,0x1
    0x2c5a537: mov    rdi,r12
    0x2c5a53a: call   1f401f0 <Types::StaticArray<GameCore::DistrictTypes, 64ul>::size() const@plt>
    0x2c5a53f: mov    eax,eax
    0x2c5a541: cmp    rbx,rax
    0x2c5a544: jb     2c5a4d0
    0x2c5a546: pop    rbx
    0x2c5a547: pop    r12
    0x2c5a549: pop    r13
    0x2c5a54b: pop    r14
    0x2c5a54d: pop    r15
    0x2c5a54f: ret
    */
    throw "TODO: reconstruct 0x2c5a4a0";
}
// XP2 pending 0x2c5a5c0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5a5c0: push   rbp
    0x2c5a5c1: push   r14
    0x2c5a5c3: push   rbx
    0x2c5a5c4: sub    rsp,0x10
    0x2c5a5c8: mov    rbx,rsi
    0x2c5a5cb: mov    r14,rdi
    0x2c5a5ce: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5a5d6: lea    rsi,[rsp+0xc]
    0x2c5a5db: mov    rdi,rbx
    0x2c5a5de: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5a5e3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5a5e7: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a5ec: mov    rdi,rbx
    0x2c5a5ef: mov    esi,ebp
    0x2c5a5f1: mov    rdx,rax
    0x2c5a5f4: call   1f009f0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c5a5f9: lea    rsi,[r14+0x110]
    0x2c5a600: mov    rdi,rbx
    0x2c5a603: call   1f70e80 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5a608: lea    rsi,[r14+0xc]
    0x2c5a60c: mov    rdi,rbx
    0x2c5a60f: call   1e3ec80 <Serialization::OStream& Serialization::operator<< <GameCore::DistrictTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul> const&)@plt>
    0x2c5a614: mov    rax,rbx
    0x2c5a617: add    rsp,0x10
    0x2c5a61b: pop    rbx
    0x2c5a61c: pop    r14
    0x2c5a61e: pop    rbp
    0x2c5a61f: ret
    */
    throw "TODO: reconstruct 0x2c5a5c0";
}
// XP2 pending 0x2c5a620
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5a620: push   r14
    0x2c5a622: push   rbx
    0x2c5a623: sub    rsp,0x18
    0x2c5a627: mov    r14,rsi
    0x2c5a62a: mov    rbx,rdi
    0x2c5a62d: lea    rsi,[rsp+0xc]
    0x2c5a632: mov    rdi,r14
    0x2c5a635: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5a63a: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x2c5a63f: mov    rdi,r14
    0x2c5a642: mov    rsi,rax
    0x2c5a645: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x2c5a64a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5a64d: lea    rsi,[rbx+0x110]
    0x2c5a654: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5a658: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5a660: lea    rcx,[rsp+0x14]
    0x2c5a665: mov    rdi,r14
    0x2c5a668: mov    r8,rsi
    0x2c5a66b: call   1edd810 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5a670: add    rbx,0xc
    0x2c5a674: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5a678: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5a680: lea    rcx,[rsp+0x10]
    0x2c5a685: mov    rdi,r14
    0x2c5a688: mov    rsi,rbx
    0x2c5a68b: mov    r8,rbx
    0x2c5a68e: call   1e79b60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::DistrictTypes, 64ul>, Types::StaticArray<GameCore::DistrictTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::DistrictTypes, 64ul>&)@plt>
    0x2c5a693: mov    rax,r14
    0x2c5a696: add    rsp,0x18
    0x2c5a69a: pop    rbx
    0x2c5a69b: pop    r14
    0x2c5a69d: ret
    */
    throw "TODO: reconstruct 0x2c5a620";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionFeatureTarget
// XP2 pending 0x2c5f590
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f590: push   rbx
    0x2c5f591: mov    rbx,rdi
    0x2c5f594: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f599: mov    rax,QWORD PTR [rip+0xeb44f8]        # 3b13a98 <vtable for GameCore::Congress::ResolutionFeatureTarget+0x2a750>
    0x2c5f5a0: add    rax,0x10
    0x2c5f5a4: mov    QWORD PTR [rbx],rax
    0x2c5f5a7: add    rbx,0x110
    0x2c5f5ae: mov    rdi,rbx
    0x2c5f5b1: pop    rbx
    0x2c5f5b2: jmp    1e6a3a0 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f590";
}
// XP2 pending 0x2c63be0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63be0: mov    rax,QWORD PTR [rip+0xeafeb1]        # 3b13a98 <vtable for GameCore::Congress::ResolutionFeatureTarget+0x2a750>
    0x2c63be7: add    rax,0x10
    0x2c63beb: mov    QWORD PTR [rdi],rax
    0x2c63bee: add    rdi,0x110
    0x2c63bf5: jmp    1f76640 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63be0";
}
// XP2 pending 0x2c5e570
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5e570: push   r14
    0x2c5e572: push   rbx
    0x2c5e573: push   rax
    0x2c5e574: mov    rbx,rsi
    0x2c5e577: mov    r14,rdi
    0x2c5e57a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e57f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5e582: mov    rdi,rax
    0x2c5e585: call   1e6f930 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::Find(unsigned int) const@plt>
    0x2c5e58a: test   rax,rax
    0x2c5e58d: je     2c5e5a4
    0x2c5e58f: mov    rdi,rax
    0x2c5e592: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5e597: mov    rdi,r14
    0x2c5e59a: mov    rsi,rax
    0x2c5e59d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e5a2: jmp    2c5e5ac
    0x2c5e5a4: mov    rdi,r14
    0x2c5e5a7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5e5ac: mov    rax,r14
    0x2c5e5af: add    rsp,0x8
    0x2c5e5b3: pop    rbx
    0x2c5e5b4: pop    r14
    0x2c5e5b6: ret
    */
    throw "TODO: reconstruct 0x2c5e570";
}
// XP2 pending 0x2c5e6d0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5e6d0: push   rbp
    0x2c5e6d1: push   r15
    0x2c5e6d3: push   r14
    0x2c5e6d5: push   r13
    0x2c5e6d7: push   r12
    0x2c5e6d9: push   rbx
    0x2c5e6da: push   rax
    0x2c5e6db: mov    r14,rdx
    0x2c5e6de: mov    ebp,esi
    0x2c5e6e0: mov    rbx,rdi
    0x2c5e6e3: mov    rdi,r14
    0x2c5e6e6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e6eb: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e6f0: mov    r15,rax
    0x2c5e6f3: add    rbx,0x110
    0x2c5e6fa: movsxd rsi,ebp
    0x2c5e6fd: mov    rdi,rbx
    0x2c5e700: call   1e53e20 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e705: mov    rbp,rax
    0x2c5e708: mov    rdi,rbp
    0x2c5e70b: call   1f75e50 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e710: mov    rbx,rax
    0x2c5e713: mov    rdi,rbp
    0x2c5e716: call   1e02bb0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e71b: mov    r12,rax
    0x2c5e71e: cmp    rbx,r12
    0x2c5e721: je     2c5e76e
    0x2c5e723: mov    r13,rsp
    0x2c5e726: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e730: mov    esi,DWORD PTR [rbx]
    0x2c5e732: mov    rdi,r15
    0x2c5e735: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5e73a: test   rax,rax
    0x2c5e73d: je     2c5e765
    0x2c5e73f: mov    rdi,rax
    0x2c5e742: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x2c5e747: mov    rdi,r13
    0x2c5e74a: mov    rsi,rax
    0x2c5e74d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e752: mov    rdi,r14
    0x2c5e755: mov    rsi,r13
    0x2c5e758: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e75d: mov    rdi,r13
    0x2c5e760: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e765: add    rbx,0x4
    0x2c5e769: cmp    r12,rbx
    0x2c5e76c: jne    2c5e730
    0x2c5e76e: add    rsp,0x8
    0x2c5e772: pop    rbx
    0x2c5e773: pop    r12
    0x2c5e775: pop    r13
    0x2c5e777: pop    r14
    0x2c5e779: pop    r15
    0x2c5e77b: pop    rbp
    0x2c5e77c: ret
    0x2c5e77d: mov    rbx,rax
    0x2c5e780: mov    rdi,rsp
    0x2c5e783: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e788: mov    rdi,rbx
    0x2c5e78b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5e6d0";
}
// XP2 pending 0x2c5e790
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5e790: push   rbp
    0x2c5e791: push   r15
    0x2c5e793: push   r14
    0x2c5e795: push   r13
    0x2c5e797: push   r12
    0x2c5e799: push   rbx
    0x2c5e79a: push   rax
    0x2c5e79b: mov    r14,rdx
    0x2c5e79e: mov    ebp,esi
    0x2c5e7a0: mov    rbx,rdi
    0x2c5e7a3: mov    rdi,r14
    0x2c5e7a6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5e7ab: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5e7b0: mov    r15,rax
    0x2c5e7b3: add    rbx,0x110
    0x2c5e7ba: movsxd rsi,ebp
    0x2c5e7bd: mov    rdi,rbx
    0x2c5e7c0: call   1e53e20 <Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5e7c5: mov    rbp,rax
    0x2c5e7c8: mov    rdi,rbp
    0x2c5e7cb: call   1f75e50 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5e7d0: mov    rbx,rax
    0x2c5e7d3: mov    rdi,rbp
    0x2c5e7d6: call   1e02bb0 <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5e7db: mov    r12,rax
    0x2c5e7de: cmp    rbx,r12
    0x2c5e7e1: je     2c5e82e
    0x2c5e7e3: mov    r13,rsp
    0x2c5e7e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5e7f0: mov    esi,DWORD PTR [rbx]
    0x2c5e7f2: mov    rdi,r15
    0x2c5e7f5: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5e7fa: test   rax,rax
    0x2c5e7fd: je     2c5e825
    0x2c5e7ff: mov    rdi,rax
    0x2c5e802: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5e807: mov    rdi,r13
    0x2c5e80a: mov    rsi,rax
    0x2c5e80d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5e812: mov    rdi,r14
    0x2c5e815: mov    rsi,r13
    0x2c5e818: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5e81d: mov    rdi,r13
    0x2c5e820: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e825: add    rbx,0x4
    0x2c5e829: cmp    r12,rbx
    0x2c5e82c: jne    2c5e7f0
    0x2c5e82e: add    rsp,0x8
    0x2c5e832: pop    rbx
    0x2c5e833: pop    r12
    0x2c5e835: pop    r13
    0x2c5e837: pop    r14
    0x2c5e839: pop    r15
    0x2c5e83b: pop    rbp
    0x2c5e83c: ret
    0x2c5e83d: mov    rbx,rax
    0x2c5e840: mov    rdi,rsp
    0x2c5e843: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5e848: mov    rdi,rbx
    0x2c5e84b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5e790";
}
// XP2 pending 0x2c5ea00
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5ea00: push   r15
    0x2c5ea02: push   r14
    0x2c5ea04: push   r13
    0x2c5ea06: push   r12
    0x2c5ea08: push   rbx
    0x2c5ea09: mov    r14,rsi
    0x2c5ea0c: mov    r12,rdi
    0x2c5ea0f: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5ea14: mov    r15,rax
    0x2c5ea17: add    r12,0xc
    0x2c5ea1b: mov    rdi,r12
    0x2c5ea1e: call   1eb9c10 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::size() const@plt>
    0x2c5ea23: test   eax,eax
    0x2c5ea25: je     2c5eaa6
    0x2c5ea27: xor    ebx,ebx
    0x2c5ea29: nop    DWORD PTR [rax+0x0]
    0x2c5ea30: mov    rdi,r12
    0x2c5ea33: mov    rsi,rbx
    0x2c5ea36: call   1ea1100 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ea3b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5ea3e: je     2c5ea80
    0x2c5ea40: mov    rdi,r12
    0x2c5ea43: mov    rsi,rbx
    0x2c5ea46: call   1ea1100 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ea4b: mov    esi,DWORD PTR [rax]
    0x2c5ea4d: mov    rdi,r15
    0x2c5ea50: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x2c5ea55: test   rax,rax
    0x2c5ea58: je     2c5ea80
    0x2c5ea5a: mov    rdi,rax
    0x2c5ea5d: call   1ead990 <GameCore::Definition::Feature::GetName() const@plt>
    0x2c5ea62: mov    r13,rax
    0x2c5ea65: mov    rdi,r14
    0x2c5ea68: mov    rsi,rbx
    0x2c5ea6b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ea70: mov    rdi,rax
    0x2c5ea73: mov    rsi,r13
    0x2c5ea76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5ea7b: jmp    2c5ea93
    0x2c5ea7d: nop    DWORD PTR [rax]
    0x2c5ea80: mov    rdi,r14
    0x2c5ea83: mov    rsi,rbx
    0x2c5ea86: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ea8b: mov    rdi,rax
    0x2c5ea8e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ea93: add    rbx,0x1
    0x2c5ea97: mov    rdi,r12
    0x2c5ea9a: call   1eb9c10 <Types::StaticArray<GameCore::FeatureTypes, 64ul>::size() const@plt>
    0x2c5ea9f: mov    eax,eax
    0x2c5eaa1: cmp    rbx,rax
    0x2c5eaa4: jb     2c5ea30
    0x2c5eaa6: pop    rbx
    0x2c5eaa7: pop    r12
    0x2c5eaa9: pop    r13
    0x2c5eaab: pop    r14
    0x2c5eaad: pop    r15
    0x2c5eaaf: ret
    */
    throw "TODO: reconstruct 0x2c5ea00";
}
// XP2 pending 0x2c5eb20
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5eb20: push   rbp
    0x2c5eb21: push   r14
    0x2c5eb23: push   rbx
    0x2c5eb24: sub    rsp,0x10
    0x2c5eb28: mov    rbx,rsi
    0x2c5eb2b: mov    r14,rdi
    0x2c5eb2e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5eb36: lea    rsi,[rsp+0xc]
    0x2c5eb3b: mov    rdi,rbx
    0x2c5eb3e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5eb43: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5eb47: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5eb4c: mov    rdi,rbx
    0x2c5eb4f: mov    esi,ebp
    0x2c5eb51: mov    rdx,rax
    0x2c5eb54: call   1ed44b0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x2c5eb59: lea    rsi,[r14+0x110]
    0x2c5eb60: mov    rdi,rbx
    0x2c5eb63: call   1f27d80 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5eb68: lea    rsi,[r14+0xc]
    0x2c5eb6c: mov    rdi,rbx
    0x2c5eb6f: call   1eb0bd0 <Serialization::OStream& Serialization::operator<< <GameCore::FeatureTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul> const&)@plt>
    0x2c5eb74: mov    rax,rbx
    0x2c5eb77: add    rsp,0x10
    0x2c5eb7b: pop    rbx
    0x2c5eb7c: pop    r14
    0x2c5eb7e: pop    rbp
    0x2c5eb7f: ret
    */
    throw "TODO: reconstruct 0x2c5eb20";
}
// XP2 pending 0x2c5eb80
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5eb80: push   r14
    0x2c5eb82: push   rbx
    0x2c5eb83: sub    rsp,0x18
    0x2c5eb87: mov    r14,rsi
    0x2c5eb8a: mov    rbx,rdi
    0x2c5eb8d: lea    rsi,[rsp+0xc]
    0x2c5eb92: mov    rdi,r14
    0x2c5eb95: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5eb9a: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x2c5eb9f: mov    rdi,r14
    0x2c5eba2: mov    rsi,rax
    0x2c5eba5: call   1eb5320 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature> const&)@plt>
    0x2c5ebaa: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ebad: lea    rsi,[rbx+0x110]
    0x2c5ebb4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ebb8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5ebc0: lea    rcx,[rsp+0x14]
    0x2c5ebc5: mov    rdi,r14
    0x2c5ebc8: mov    r8,rsi
    0x2c5ebcb: call   1f1f210 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::FeatureTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ebd0: add    rbx,0xc
    0x2c5ebd4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ebd8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5ebe0: lea    rcx,[rsp+0x10]
    0x2c5ebe5: mov    rdi,r14
    0x2c5ebe8: mov    rsi,rbx
    0x2c5ebeb: mov    r8,rbx
    0x2c5ebee: call   1f21a60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::FeatureTypes, 64ul>, Types::StaticArray<GameCore::FeatureTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::FeatureTypes, 64ul>&)@plt>
    0x2c5ebf3: mov    rax,r14
    0x2c5ebf6: add    rsp,0x18
    0x2c5ebfa: pop    rbx
    0x2c5ebfb: pop    r14
    0x2c5ebfd: ret
    */
    throw "TODO: reconstruct 0x2c5eb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernmentTarget
// XP2 pending 0x2c5f410
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f410: push   rbx
    0x2c5f411: mov    rbx,rdi
    0x2c5f414: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f419: mov    rax,QWORD PTR [rip+0xeb56e0]        # 3b14b00 <vtable for GameCore::Congress::ResolutionGovernmentTarget+0x2c4b8>
    0x2c5f420: add    rax,0x10
    0x2c5f424: mov    QWORD PTR [rbx],rax
    0x2c5f427: add    rbx,0x110
    0x2c5f42e: mov    rdi,rbx
    0x2c5f431: pop    rbx
    0x2c5f432: jmp    1e50950 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f410";
}
// XP2 pending 0x2c631e0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c631e0: mov    rax,QWORD PTR [rip+0xeb1919]        # 3b14b00 <vtable for GameCore::Congress::ResolutionGovernmentTarget+0x2c4b8>
    0x2c631e7: add    rax,0x10
    0x2c631eb: mov    QWORD PTR [rdi],rax
    0x2c631ee: add    rdi,0x110
    0x2c631f5: jmp    1e1d240 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c631e0";
}
// XP2 pending 0x2c5adf0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5adf0: push   r14
    0x2c5adf2: push   rbx
    0x2c5adf3: push   rax
    0x2c5adf4: mov    rbx,rsi
    0x2c5adf7: mov    r14,rdi
    0x2c5adfa: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5adff: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5ae02: mov    rdi,rax
    0x2c5ae05: call   1eeb9f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::Find(unsigned int) const@plt>
    0x2c5ae0a: test   rax,rax
    0x2c5ae0d: je     2c5ae24
    0x2c5ae0f: mov    rdi,rax
    0x2c5ae12: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5ae17: mov    rdi,r14
    0x2c5ae1a: mov    rsi,rax
    0x2c5ae1d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ae22: jmp    2c5ae2c
    0x2c5ae24: mov    rdi,r14
    0x2c5ae27: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5ae2c: mov    rax,r14
    0x2c5ae2f: add    rsp,0x8
    0x2c5ae33: pop    rbx
    0x2c5ae34: pop    r14
    0x2c5ae36: ret
    */
    throw "TODO: reconstruct 0x2c5adf0";
}
// XP2 pending 0x2c5af50
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5af50: push   rbp
    0x2c5af51: push   r15
    0x2c5af53: push   r14
    0x2c5af55: push   r13
    0x2c5af57: push   r12
    0x2c5af59: push   rbx
    0x2c5af5a: push   rax
    0x2c5af5b: mov    r14,rdx
    0x2c5af5e: mov    ebp,esi
    0x2c5af60: mov    rbx,rdi
    0x2c5af63: mov    rdi,r14
    0x2c5af66: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5af6b: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5af70: mov    r15,rax
    0x2c5af73: add    rbx,0x110
    0x2c5af7a: movsxd rsi,ebp
    0x2c5af7d: mov    rdi,rbx
    0x2c5af80: call   1ec05c0 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5af85: mov    rbp,rax
    0x2c5af88: mov    rdi,rbp
    0x2c5af8b: call   1f39230 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5af90: mov    rbx,rax
    0x2c5af93: mov    rdi,rbp
    0x2c5af96: call   1e05eb0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5af9b: mov    r12,rax
    0x2c5af9e: cmp    rbx,r12
    0x2c5afa1: je     2c5afee
    0x2c5afa3: mov    r13,rsp
    0x2c5afa6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5afb0: mov    esi,DWORD PTR [rbx]
    0x2c5afb2: mov    rdi,r15
    0x2c5afb5: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5afba: test   rax,rax
    0x2c5afbd: je     2c5afe5
    0x2c5afbf: mov    rdi,rax
    0x2c5afc2: call   1f2c3c0 <GameCore::Definition::Government::GetGovernmentType() const@plt>
    0x2c5afc7: mov    rdi,r13
    0x2c5afca: mov    rsi,rax
    0x2c5afcd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5afd2: mov    rdi,r14
    0x2c5afd5: mov    rsi,r13
    0x2c5afd8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5afdd: mov    rdi,r13
    0x2c5afe0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5afe5: add    rbx,0x4
    0x2c5afe9: cmp    r12,rbx
    0x2c5afec: jne    2c5afb0
    0x2c5afee: add    rsp,0x8
    0x2c5aff2: pop    rbx
    0x2c5aff3: pop    r12
    0x2c5aff5: pop    r13
    0x2c5aff7: pop    r14
    0x2c5aff9: pop    r15
    0x2c5affb: pop    rbp
    0x2c5affc: ret
    0x2c5affd: mov    rbx,rax
    0x2c5b000: mov    rdi,rsp
    0x2c5b003: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b008: mov    rdi,rbx
    0x2c5b00b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5af50";
}
// XP2 pending 0x2c5b010
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5b010: push   rbp
    0x2c5b011: push   r15
    0x2c5b013: push   r14
    0x2c5b015: push   r13
    0x2c5b017: push   r12
    0x2c5b019: push   rbx
    0x2c5b01a: push   rax
    0x2c5b01b: mov    r14,rdx
    0x2c5b01e: mov    ebp,esi
    0x2c5b020: mov    rbx,rdi
    0x2c5b023: mov    rdi,r14
    0x2c5b026: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b02b: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b030: mov    r15,rax
    0x2c5b033: add    rbx,0x110
    0x2c5b03a: movsxd rsi,ebp
    0x2c5b03d: mov    rdi,rbx
    0x2c5b040: call   1ec05c0 <Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b045: mov    rbp,rax
    0x2c5b048: mov    rdi,rbp
    0x2c5b04b: call   1f39230 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b050: mov    rbx,rax
    0x2c5b053: mov    rdi,rbp
    0x2c5b056: call   1e05eb0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b05b: mov    r12,rax
    0x2c5b05e: cmp    rbx,r12
    0x2c5b061: je     2c5b0ae
    0x2c5b063: mov    r13,rsp
    0x2c5b066: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b070: mov    esi,DWORD PTR [rbx]
    0x2c5b072: mov    rdi,r15
    0x2c5b075: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5b07a: test   rax,rax
    0x2c5b07d: je     2c5b0a5
    0x2c5b07f: mov    rdi,rax
    0x2c5b082: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5b087: mov    rdi,r13
    0x2c5b08a: mov    rsi,rax
    0x2c5b08d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b092: mov    rdi,r14
    0x2c5b095: mov    rsi,r13
    0x2c5b098: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b09d: mov    rdi,r13
    0x2c5b0a0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b0a5: add    rbx,0x4
    0x2c5b0a9: cmp    r12,rbx
    0x2c5b0ac: jne    2c5b070
    0x2c5b0ae: add    rsp,0x8
    0x2c5b0b2: pop    rbx
    0x2c5b0b3: pop    r12
    0x2c5b0b5: pop    r13
    0x2c5b0b7: pop    r14
    0x2c5b0b9: pop    r15
    0x2c5b0bb: pop    rbp
    0x2c5b0bc: ret
    0x2c5b0bd: mov    rbx,rax
    0x2c5b0c0: mov    rdi,rsp
    0x2c5b0c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b0c8: mov    rdi,rbx
    0x2c5b0cb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5b010";
}
// XP2 pending 0x2c5b280
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5b280: push   r15
    0x2c5b282: push   r14
    0x2c5b284: push   r13
    0x2c5b286: push   r12
    0x2c5b288: push   rbx
    0x2c5b289: mov    r14,rsi
    0x2c5b28c: mov    r12,rdi
    0x2c5b28f: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b294: mov    r15,rax
    0x2c5b297: add    r12,0xc
    0x2c5b29b: mov    rdi,r12
    0x2c5b29e: call   1e88b30 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::size() const@plt>
    0x2c5b2a3: test   eax,eax
    0x2c5b2a5: je     2c5b326
    0x2c5b2a7: xor    ebx,ebx
    0x2c5b2a9: nop    DWORD PTR [rax+0x0]
    0x2c5b2b0: mov    rdi,r12
    0x2c5b2b3: mov    rsi,rbx
    0x2c5b2b6: call   1e29b50 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b2bb: cmp    DWORD PTR [rax],0xffffffff
    0x2c5b2be: je     2c5b300
    0x2c5b2c0: mov    rdi,r12
    0x2c5b2c3: mov    rsi,rbx
    0x2c5b2c6: call   1e29b50 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b2cb: mov    esi,DWORD PTR [rax]
    0x2c5b2cd: mov    rdi,r15
    0x2c5b2d0: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2c5b2d5: test   rax,rax
    0x2c5b2d8: je     2c5b300
    0x2c5b2da: mov    rdi,rax
    0x2c5b2dd: call   1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2c5b2e2: mov    r13,rax
    0x2c5b2e5: mov    rdi,r14
    0x2c5b2e8: mov    rsi,rbx
    0x2c5b2eb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b2f0: mov    rdi,rax
    0x2c5b2f3: mov    rsi,r13
    0x2c5b2f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5b2fb: jmp    2c5b313
    0x2c5b2fd: nop    DWORD PTR [rax]
    0x2c5b300: mov    rdi,r14
    0x2c5b303: mov    rsi,rbx
    0x2c5b306: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b30b: mov    rdi,rax
    0x2c5b30e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5b313: add    rbx,0x1
    0x2c5b317: mov    rdi,r12
    0x2c5b31a: call   1e88b30 <Types::StaticArray<GameCore::GovernmentTypes, 64ul>::size() const@plt>
    0x2c5b31f: mov    eax,eax
    0x2c5b321: cmp    rbx,rax
    0x2c5b324: jb     2c5b2b0
    0x2c5b326: pop    rbx
    0x2c5b327: pop    r12
    0x2c5b329: pop    r13
    0x2c5b32b: pop    r14
    0x2c5b32d: pop    r15
    0x2c5b32f: ret
    */
    throw "TODO: reconstruct 0x2c5b280";
}
// XP2 pending 0x2c5b3a0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5b3a0: push   rbp
    0x2c5b3a1: push   r14
    0x2c5b3a3: push   rbx
    0x2c5b3a4: sub    rsp,0x10
    0x2c5b3a8: mov    rbx,rsi
    0x2c5b3ab: mov    r14,rdi
    0x2c5b3ae: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5b3b6: lea    rsi,[rsp+0xc]
    0x2c5b3bb: mov    rdi,rbx
    0x2c5b3be: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5b3c3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5b3c7: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b3cc: mov    rdi,rbx
    0x2c5b3cf: mov    esi,ebp
    0x2c5b3d1: mov    rdx,rax
    0x2c5b3d4: call   1f696d0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x2c5b3d9: lea    rsi,[r14+0x110]
    0x2c5b3e0: mov    rdi,rbx
    0x2c5b3e3: call   1f7c340 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5b3e8: lea    rsi,[r14+0xc]
    0x2c5b3ec: mov    rdi,rbx
    0x2c5b3ef: call   1eece40 <Serialization::OStream& Serialization::operator<< <GameCore::GovernmentTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul> const&)@plt>
    0x2c5b3f4: mov    rax,rbx
    0x2c5b3f7: add    rsp,0x10
    0x2c5b3fb: pop    rbx
    0x2c5b3fc: pop    r14
    0x2c5b3fe: pop    rbp
    0x2c5b3ff: ret
    */
    throw "TODO: reconstruct 0x2c5b3a0";
}
// XP2 pending 0x2c5b400
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5b400: push   r14
    0x2c5b402: push   rbx
    0x2c5b403: sub    rsp,0x18
    0x2c5b407: mov    r14,rsi
    0x2c5b40a: mov    rbx,rdi
    0x2c5b40d: lea    rsi,[rsp+0xc]
    0x2c5b412: mov    rdi,r14
    0x2c5b415: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5b41a: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2c5b41f: mov    rdi,r14
    0x2c5b422: mov    rsi,rax
    0x2c5b425: call   1eeb8f0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government> const&)@plt>
    0x2c5b42a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5b42d: lea    rsi,[rbx+0x110]
    0x2c5b434: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5b438: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5b440: lea    rcx,[rsp+0x14]
    0x2c5b445: mov    rdi,r14
    0x2c5b448: mov    r8,rsi
    0x2c5b44b: call   1ea7800 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5b450: add    rbx,0xc
    0x2c5b454: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5b458: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5b460: lea    rcx,[rsp+0x10]
    0x2c5b465: mov    rdi,r14
    0x2c5b468: mov    rsi,rbx
    0x2c5b46b: mov    r8,rbx
    0x2c5b46e: call   1f27400 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernmentTypes, 64ul>, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernmentTypes, 64ul>&)@plt>
    0x2c5b473: mov    rax,r14
    0x2c5b476: add    rsp,0x18
    0x2c5b47a: pop    rbx
    0x2c5b47b: pop    r14
    0x2c5b47d: ret
    */
    throw "TODO: reconstruct 0x2c5b400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGovernorTarget
// XP2 pending 0x2c5f500
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f500: push   rbx
    0x2c5f501: mov    rbx,rdi
    0x2c5f504: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f509: mov    rax,QWORD PTR [rip+0xeb4e00]        # 3b14310 <vtable for GameCore::Congress::ResolutionGovernorTarget+0x2b4a8>
    0x2c5f510: add    rax,0x10
    0x2c5f514: mov    QWORD PTR [rbx],rax
    0x2c5f517: add    rbx,0x110
    0x2c5f51e: mov    rdi,rbx
    0x2c5f521: pop    rbx
    0x2c5f522: jmp    1ee0f30 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f500";
}
// XP2 pending 0x2c63820
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63820: mov    rax,QWORD PTR [rip+0xeb0ae9]        # 3b14310 <vtable for GameCore::Congress::ResolutionGovernorTarget+0x2b4a8>
    0x2c63827: add    rax,0x10
    0x2c6382b: mov    QWORD PTR [rdi],rax
    0x2c6382e: add    rdi,0x110
    0x2c63835: jmp    1f04f40 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63820";
}
// XP2 pending 0x2c5d0a0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5d0a0: push   r14
    0x2c5d0a2: push   rbx
    0x2c5d0a3: push   rax
    0x2c5d0a4: mov    rbx,rsi
    0x2c5d0a7: mov    r14,rdi
    0x2c5d0aa: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d0af: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5d0b2: mov    rdi,rax
    0x2c5d0b5: call   1f23680 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::Find(unsigned int) const@plt>
    0x2c5d0ba: test   rax,rax
    0x2c5d0bd: je     2c5d0d4
    0x2c5d0bf: mov    rdi,rax
    0x2c5d0c2: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d0c7: mov    rdi,r14
    0x2c5d0ca: mov    rsi,rax
    0x2c5d0cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d0d2: jmp    2c5d0dc
    0x2c5d0d4: mov    rdi,r14
    0x2c5d0d7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5d0dc: mov    rax,r14
    0x2c5d0df: add    rsp,0x8
    0x2c5d0e3: pop    rbx
    0x2c5d0e4: pop    r14
    0x2c5d0e6: ret
    */
    throw "TODO: reconstruct 0x2c5d0a0";
}
// XP2 pending 0x2c5d200
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5d200: push   rbp
    0x2c5d201: push   r15
    0x2c5d203: push   r14
    0x2c5d205: push   r13
    0x2c5d207: push   r12
    0x2c5d209: push   rbx
    0x2c5d20a: push   rax
    0x2c5d20b: mov    r14,rdx
    0x2c5d20e: mov    ebp,esi
    0x2c5d210: mov    rbx,rdi
    0x2c5d213: mov    rdi,r14
    0x2c5d216: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d21b: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d220: mov    r15,rax
    0x2c5d223: add    rbx,0x110
    0x2c5d22a: movsxd rsi,ebp
    0x2c5d22d: mov    rdi,rbx
    0x2c5d230: call   1ee5ca0 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d235: mov    rbp,rax
    0x2c5d238: mov    rdi,rbp
    0x2c5d23b: call   1e25d00 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d240: mov    rbx,rax
    0x2c5d243: mov    rdi,rbp
    0x2c5d246: call   1e6a760 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d24b: mov    r12,rax
    0x2c5d24e: cmp    rbx,r12
    0x2c5d251: je     2c5d29e
    0x2c5d253: mov    r13,rsp
    0x2c5d256: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d260: mov    esi,DWORD PTR [rbx]
    0x2c5d262: mov    rdi,r15
    0x2c5d265: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d26a: test   rax,rax
    0x2c5d26d: je     2c5d295
    0x2c5d26f: mov    rdi,rax
    0x2c5d272: call   1f694b0 <GameCore::Definition::Governor::GetGovernorType() const@plt>
    0x2c5d277: mov    rdi,r13
    0x2c5d27a: mov    rsi,rax
    0x2c5d27d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d282: mov    rdi,r14
    0x2c5d285: mov    rsi,r13
    0x2c5d288: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d28d: mov    rdi,r13
    0x2c5d290: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d295: add    rbx,0x4
    0x2c5d299: cmp    r12,rbx
    0x2c5d29c: jne    2c5d260
    0x2c5d29e: add    rsp,0x8
    0x2c5d2a2: pop    rbx
    0x2c5d2a3: pop    r12
    0x2c5d2a5: pop    r13
    0x2c5d2a7: pop    r14
    0x2c5d2a9: pop    r15
    0x2c5d2ab: pop    rbp
    0x2c5d2ac: ret
    0x2c5d2ad: mov    rbx,rax
    0x2c5d2b0: mov    rdi,rsp
    0x2c5d2b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d2b8: mov    rdi,rbx
    0x2c5d2bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5d200";
}
// XP2 pending 0x2c5d2c0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5d2c0: push   rbp
    0x2c5d2c1: push   r15
    0x2c5d2c3: push   r14
    0x2c5d2c5: push   r13
    0x2c5d2c7: push   r12
    0x2c5d2c9: push   rbx
    0x2c5d2ca: push   rax
    0x2c5d2cb: mov    r14,rdx
    0x2c5d2ce: mov    ebp,esi
    0x2c5d2d0: mov    rbx,rdi
    0x2c5d2d3: mov    rdi,r14
    0x2c5d2d6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d2db: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d2e0: mov    r15,rax
    0x2c5d2e3: add    rbx,0x110
    0x2c5d2ea: movsxd rsi,ebp
    0x2c5d2ed: mov    rdi,rbx
    0x2c5d2f0: call   1ee5ca0 <Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d2f5: mov    rbp,rax
    0x2c5d2f8: mov    rdi,rbp
    0x2c5d2fb: call   1e25d00 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d300: mov    rbx,rax
    0x2c5d303: mov    rdi,rbp
    0x2c5d306: call   1e6a760 <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d30b: mov    r12,rax
    0x2c5d30e: cmp    rbx,r12
    0x2c5d311: je     2c5d35e
    0x2c5d313: mov    r13,rsp
    0x2c5d316: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d320: mov    esi,DWORD PTR [rbx]
    0x2c5d322: mov    rdi,r15
    0x2c5d325: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d32a: test   rax,rax
    0x2c5d32d: je     2c5d355
    0x2c5d32f: mov    rdi,rax
    0x2c5d332: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d337: mov    rdi,r13
    0x2c5d33a: mov    rsi,rax
    0x2c5d33d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d342: mov    rdi,r14
    0x2c5d345: mov    rsi,r13
    0x2c5d348: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d34d: mov    rdi,r13
    0x2c5d350: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d355: add    rbx,0x4
    0x2c5d359: cmp    r12,rbx
    0x2c5d35c: jne    2c5d320
    0x2c5d35e: add    rsp,0x8
    0x2c5d362: pop    rbx
    0x2c5d363: pop    r12
    0x2c5d365: pop    r13
    0x2c5d367: pop    r14
    0x2c5d369: pop    r15
    0x2c5d36b: pop    rbp
    0x2c5d36c: ret
    0x2c5d36d: mov    rbx,rax
    0x2c5d370: mov    rdi,rsp
    0x2c5d373: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d378: mov    rdi,rbx
    0x2c5d37b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5d2c0";
}
// XP2 pending 0x2c5d530
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5d530: push   r15
    0x2c5d532: push   r14
    0x2c5d534: push   r13
    0x2c5d536: push   r12
    0x2c5d538: push   rbx
    0x2c5d539: mov    r14,rsi
    0x2c5d53c: mov    r12,rdi
    0x2c5d53f: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d544: mov    r15,rax
    0x2c5d547: add    r12,0xc
    0x2c5d54b: mov    rdi,r12
    0x2c5d54e: call   1f250f0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::size() const@plt>
    0x2c5d553: test   eax,eax
    0x2c5d555: je     2c5d5d6
    0x2c5d557: xor    ebx,ebx
    0x2c5d559: nop    DWORD PTR [rax+0x0]
    0x2c5d560: mov    rdi,r12
    0x2c5d563: mov    rsi,rbx
    0x2c5d566: call   1e55fd0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d56b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5d56e: je     2c5d5b0
    0x2c5d570: mov    rdi,r12
    0x2c5d573: mov    rsi,rbx
    0x2c5d576: call   1e55fd0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d57b: mov    esi,DWORD PTR [rax]
    0x2c5d57d: mov    rdi,r15
    0x2c5d580: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x2c5d585: test   rax,rax
    0x2c5d588: je     2c5d5b0
    0x2c5d58a: mov    rdi,rax
    0x2c5d58d: call   1e41d50 <GameCore::Definition::Governor::GetName() const@plt>
    0x2c5d592: mov    r13,rax
    0x2c5d595: mov    rdi,r14
    0x2c5d598: mov    rsi,rbx
    0x2c5d59b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5d5a0: mov    rdi,rax
    0x2c5d5a3: mov    rsi,r13
    0x2c5d5a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5d5ab: jmp    2c5d5c3
    0x2c5d5ad: nop    DWORD PTR [rax]
    0x2c5d5b0: mov    rdi,r14
    0x2c5d5b3: mov    rsi,rbx
    0x2c5d5b6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5d5bb: mov    rdi,rax
    0x2c5d5be: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5d5c3: add    rbx,0x1
    0x2c5d5c7: mov    rdi,r12
    0x2c5d5ca: call   1f250f0 <Types::StaticArray<GameCore::GovernorTypes, 64ul>::size() const@plt>
    0x2c5d5cf: mov    eax,eax
    0x2c5d5d1: cmp    rbx,rax
    0x2c5d5d4: jb     2c5d560
    0x2c5d5d6: pop    rbx
    0x2c5d5d7: pop    r12
    0x2c5d5d9: pop    r13
    0x2c5d5db: pop    r14
    0x2c5d5dd: pop    r15
    0x2c5d5df: ret
    */
    throw "TODO: reconstruct 0x2c5d530";
}
// XP2 pending 0x2c5d650
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5d650: push   rbp
    0x2c5d651: push   r14
    0x2c5d653: push   rbx
    0x2c5d654: sub    rsp,0x10
    0x2c5d658: mov    rbx,rsi
    0x2c5d65b: mov    r14,rdi
    0x2c5d65e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5d666: lea    rsi,[rsp+0xc]
    0x2c5d66b: mov    rdi,rbx
    0x2c5d66e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5d673: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5d677: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d67c: mov    rdi,rbx
    0x2c5d67f: mov    esi,ebp
    0x2c5d681: mov    rdx,rax
    0x2c5d684: call   1eec370 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x2c5d689: lea    rsi,[r14+0x110]
    0x2c5d690: mov    rdi,rbx
    0x2c5d693: call   1ec2fd0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5d698: lea    rsi,[r14+0xc]
    0x2c5d69c: mov    rdi,rbx
    0x2c5d69f: call   1f5c890 <Serialization::OStream& Serialization::operator<< <GameCore::GovernorTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul> const&)@plt>
    0x2c5d6a4: mov    rax,rbx
    0x2c5d6a7: add    rsp,0x10
    0x2c5d6ab: pop    rbx
    0x2c5d6ac: pop    r14
    0x2c5d6ae: pop    rbp
    0x2c5d6af: ret
    */
    throw "TODO: reconstruct 0x2c5d650";
}
// XP2 pending 0x2c5d6b0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5d6b0: push   r14
    0x2c5d6b2: push   rbx
    0x2c5d6b3: sub    rsp,0x18
    0x2c5d6b7: mov    r14,rsi
    0x2c5d6ba: mov    rbx,rdi
    0x2c5d6bd: lea    rsi,[rsp+0xc]
    0x2c5d6c2: mov    rdi,r14
    0x2c5d6c5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5d6ca: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2c5d6cf: mov    rdi,r14
    0x2c5d6d2: mov    rsi,rax
    0x2c5d6d5: call   1f65ce0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor> const&)@plt>
    0x2c5d6da: mov    DWORD PTR [rbx+0x8],eax
    0x2c5d6dd: lea    rsi,[rbx+0x110]
    0x2c5d6e4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d6e8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5d6f0: lea    rcx,[rsp+0x14]
    0x2c5d6f5: mov    rdi,r14
    0x2c5d6f8: mov    r8,rsi
    0x2c5d6fb: call   1f916c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GovernorTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5d700: add    rbx,0xc
    0x2c5d704: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d708: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5d710: lea    rcx,[rsp+0x10]
    0x2c5d715: mov    rdi,r14
    0x2c5d718: mov    rsi,rbx
    0x2c5d71b: mov    r8,rbx
    0x2c5d71e: call   1f25040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GovernorTypes, 64ul>, Types::StaticArray<GameCore::GovernorTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GovernorTypes, 64ul>&)@plt>
    0x2c5d723: mov    rax,r14
    0x2c5d726: add    rsp,0x18
    0x2c5d72a: pop    rbx
    0x2c5d72b: pop    r14
    0x2c5d72d: ret
    */
    throw "TODO: reconstruct 0x2c5d6b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatPersonClassTarget
// XP2 pending 0x2c5f4a0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f4a0: push   rbx
    0x2c5f4a1: mov    rbx,rdi
    0x2c5f4a4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f4a9: mov    rax,QWORD PTR [rip+0xea6ea0]        # 3b06350 <vtable for GameCore::Congress::ResolutionGreatPersonClassTarget+0x1d828>
    0x2c5f4b0: add    rax,0x10
    0x2c5f4b4: mov    QWORD PTR [rbx],rax
    0x2c5f4b7: add    rbx,0x110
    0x2c5f4be: mov    rdi,rbx
    0x2c5f4c1: pop    rbx
    0x2c5f4c2: jmp    1e76f60 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f4a0";
}
// XP2 pending 0x2c635a0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c635a0: mov    rax,QWORD PTR [rip+0xea2da9]        # 3b06350 <vtable for GameCore::Congress::ResolutionGreatPersonClassTarget+0x1d828>
    0x2c635a7: add    rax,0x10
    0x2c635ab: mov    QWORD PTR [rdi],rax
    0x2c635ae: add    rdi,0x110
    0x2c635b5: jmp    1e1c680 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c635a0";
}
// XP2 pending 0x2c5c2c0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5c2c0: push   r14
    0x2c5c2c2: push   rbx
    0x2c5c2c3: push   rax
    0x2c5c2c4: mov    rbx,rsi
    0x2c5c2c7: mov    r14,rdi
    0x2c5c2ca: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c2cf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5c2d2: mov    rdi,rax
    0x2c5c2d5: call   1f60e30 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::Find(unsigned int) const@plt>
    0x2c5c2da: test   rax,rax
    0x2c5c2dd: je     2c5c2f4
    0x2c5c2df: mov    rdi,rax
    0x2c5c2e2: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c2e7: mov    rdi,r14
    0x2c5c2ea: mov    rsi,rax
    0x2c5c2ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c2f2: jmp    2c5c2fc
    0x2c5c2f4: mov    rdi,r14
    0x2c5c2f7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5c2fc: mov    rax,r14
    0x2c5c2ff: add    rsp,0x8
    0x2c5c303: pop    rbx
    0x2c5c304: pop    r14
    0x2c5c306: ret
    */
    throw "TODO: reconstruct 0x2c5c2c0";
}
// XP2 pending 0x2c5c420
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5c420: push   rbp
    0x2c5c421: push   r15
    0x2c5c423: push   r14
    0x2c5c425: push   r13
    0x2c5c427: push   r12
    0x2c5c429: push   rbx
    0x2c5c42a: push   rax
    0x2c5c42b: mov    r14,rdx
    0x2c5c42e: mov    ebp,esi
    0x2c5c430: mov    rbx,rdi
    0x2c5c433: mov    rdi,r14
    0x2c5c436: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5c43b: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c440: mov    r15,rax
    0x2c5c443: add    rbx,0x110
    0x2c5c44a: movsxd rsi,ebp
    0x2c5c44d: mov    rdi,rbx
    0x2c5c450: call   1e3ebd0 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c455: mov    rbp,rax
    0x2c5c458: mov    rdi,rbp
    0x2c5c45b: call   1ed0080 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5c460: mov    rbx,rax
    0x2c5c463: mov    rdi,rbp
    0x2c5c466: call   1e64550 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5c46b: mov    r12,rax
    0x2c5c46e: cmp    rbx,r12
    0x2c5c471: je     2c5c4be
    0x2c5c473: mov    r13,rsp
    0x2c5c476: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5c480: mov    esi,DWORD PTR [rbx]
    0x2c5c482: mov    rdi,r15
    0x2c5c485: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c48a: test   rax,rax
    0x2c5c48d: je     2c5c4b5
    0x2c5c48f: mov    rdi,rax
    0x2c5c492: call   1f37600 <GameCore::Definition::GreatPersonClass::GetGreatPersonClassType() const@plt>
    0x2c5c497: mov    rdi,r13
    0x2c5c49a: mov    rsi,rax
    0x2c5c49d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c4a2: mov    rdi,r14
    0x2c5c4a5: mov    rsi,r13
    0x2c5c4a8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5c4ad: mov    rdi,r13
    0x2c5c4b0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c4b5: add    rbx,0x4
    0x2c5c4b9: cmp    r12,rbx
    0x2c5c4bc: jne    2c5c480
    0x2c5c4be: add    rsp,0x8
    0x2c5c4c2: pop    rbx
    0x2c5c4c3: pop    r12
    0x2c5c4c5: pop    r13
    0x2c5c4c7: pop    r14
    0x2c5c4c9: pop    r15
    0x2c5c4cb: pop    rbp
    0x2c5c4cc: ret
    0x2c5c4cd: mov    rbx,rax
    0x2c5c4d0: mov    rdi,rsp
    0x2c5c4d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c4d8: mov    rdi,rbx
    0x2c5c4db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5c420";
}
// XP2 pending 0x2c5c4e0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5c4e0: push   rbp
    0x2c5c4e1: push   r15
    0x2c5c4e3: push   r14
    0x2c5c4e5: push   r13
    0x2c5c4e7: push   r12
    0x2c5c4e9: push   rbx
    0x2c5c4ea: push   rax
    0x2c5c4eb: mov    r14,rdx
    0x2c5c4ee: mov    ebp,esi
    0x2c5c4f0: mov    rbx,rdi
    0x2c5c4f3: mov    rdi,r14
    0x2c5c4f6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5c4fb: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c500: mov    r15,rax
    0x2c5c503: add    rbx,0x110
    0x2c5c50a: movsxd rsi,ebp
    0x2c5c50d: mov    rdi,rbx
    0x2c5c510: call   1e3ebd0 <Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c515: mov    rbp,rax
    0x2c5c518: mov    rdi,rbp
    0x2c5c51b: call   1ed0080 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5c520: mov    rbx,rax
    0x2c5c523: mov    rdi,rbp
    0x2c5c526: call   1e64550 <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5c52b: mov    r12,rax
    0x2c5c52e: cmp    rbx,r12
    0x2c5c531: je     2c5c57e
    0x2c5c533: mov    r13,rsp
    0x2c5c536: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5c540: mov    esi,DWORD PTR [rbx]
    0x2c5c542: mov    rdi,r15
    0x2c5c545: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c54a: test   rax,rax
    0x2c5c54d: je     2c5c575
    0x2c5c54f: mov    rdi,rax
    0x2c5c552: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c557: mov    rdi,r13
    0x2c5c55a: mov    rsi,rax
    0x2c5c55d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c562: mov    rdi,r14
    0x2c5c565: mov    rsi,r13
    0x2c5c568: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5c56d: mov    rdi,r13
    0x2c5c570: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c575: add    rbx,0x4
    0x2c5c579: cmp    r12,rbx
    0x2c5c57c: jne    2c5c540
    0x2c5c57e: add    rsp,0x8
    0x2c5c582: pop    rbx
    0x2c5c583: pop    r12
    0x2c5c585: pop    r13
    0x2c5c587: pop    r14
    0x2c5c589: pop    r15
    0x2c5c58b: pop    rbp
    0x2c5c58c: ret
    0x2c5c58d: mov    rbx,rax
    0x2c5c590: mov    rdi,rsp
    0x2c5c593: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5c598: mov    rdi,rbx
    0x2c5c59b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5c4e0";
}
// XP2 pending 0x2c5c750
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5c750: push   r15
    0x2c5c752: push   r14
    0x2c5c754: push   r13
    0x2c5c756: push   r12
    0x2c5c758: push   rbx
    0x2c5c759: mov    r14,rsi
    0x2c5c75c: mov    r12,rdi
    0x2c5c75f: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c764: mov    r15,rax
    0x2c5c767: add    r12,0xc
    0x2c5c76b: mov    rdi,r12
    0x2c5c76e: call   1ec9710 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::size() const@plt>
    0x2c5c773: test   eax,eax
    0x2c5c775: je     2c5c7f6
    0x2c5c777: xor    ebx,ebx
    0x2c5c779: nop    DWORD PTR [rax+0x0]
    0x2c5c780: mov    rdi,r12
    0x2c5c783: mov    rsi,rbx
    0x2c5c786: call   1f719a0 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c78b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5c78e: je     2c5c7d0
    0x2c5c790: mov    rdi,r12
    0x2c5c793: mov    rsi,rbx
    0x2c5c796: call   1f719a0 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c79b: mov    esi,DWORD PTR [rax]
    0x2c5c79d: mov    rdi,r15
    0x2c5c7a0: call   1f58250 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::At(unsigned int) const@plt>
    0x2c5c7a5: test   rax,rax
    0x2c5c7a8: je     2c5c7d0
    0x2c5c7aa: mov    rdi,rax
    0x2c5c7ad: call   1e88200 <GameCore::Definition::GreatPersonClass::GetName() const@plt>
    0x2c5c7b2: mov    r13,rax
    0x2c5c7b5: mov    rdi,r14
    0x2c5c7b8: mov    rsi,rbx
    0x2c5c7bb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c7c0: mov    rdi,rax
    0x2c5c7c3: mov    rsi,r13
    0x2c5c7c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5c7cb: jmp    2c5c7e3
    0x2c5c7cd: nop    DWORD PTR [rax]
    0x2c5c7d0: mov    rdi,r14
    0x2c5c7d3: mov    rsi,rbx
    0x2c5c7d6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c7db: mov    rdi,rax
    0x2c5c7de: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5c7e3: add    rbx,0x1
    0x2c5c7e7: mov    rdi,r12
    0x2c5c7ea: call   1ec9710 <Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>::size() const@plt>
    0x2c5c7ef: mov    eax,eax
    0x2c5c7f1: cmp    rbx,rax
    0x2c5c7f4: jb     2c5c780
    0x2c5c7f6: pop    rbx
    0x2c5c7f7: pop    r12
    0x2c5c7f9: pop    r13
    0x2c5c7fb: pop    r14
    0x2c5c7fd: pop    r15
    0x2c5c7ff: ret
    */
    throw "TODO: reconstruct 0x2c5c750";
}
// XP2 pending 0x2c5c870
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5c870: push   rbp
    0x2c5c871: push   r14
    0x2c5c873: push   rbx
    0x2c5c874: sub    rsp,0x10
    0x2c5c878: mov    rbx,rsi
    0x2c5c87b: mov    r14,rdi
    0x2c5c87e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5c886: lea    rsi,[rsp+0xc]
    0x2c5c88b: mov    rdi,rbx
    0x2c5c88e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5c893: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5c897: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c89c: mov    rdi,rbx
    0x2c5c89f: mov    esi,ebp
    0x2c5c8a1: mov    rdx,rax
    0x2c5c8a4: call   1f4ff40 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c5c8a9: lea    rsi,[r14+0x110]
    0x2c5c8b0: mov    rdi,rbx
    0x2c5c8b3: call   1f5bbe0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5c8b8: lea    rsi,[r14+0xc]
    0x2c5c8bc: mov    rdi,rbx
    0x2c5c8bf: call   1eeb930 <Serialization::OStream& Serialization::operator<< <GameCore::GreatPersonClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul> const&)@plt>
    0x2c5c8c4: mov    rax,rbx
    0x2c5c8c7: add    rsp,0x10
    0x2c5c8cb: pop    rbx
    0x2c5c8cc: pop    r14
    0x2c5c8ce: pop    rbp
    0x2c5c8cf: ret
    */
    throw "TODO: reconstruct 0x2c5c870";
}
// XP2 pending 0x2c5c8d0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5c8d0: push   r14
    0x2c5c8d2: push   rbx
    0x2c5c8d3: sub    rsp,0x18
    0x2c5c8d7: mov    r14,rsi
    0x2c5c8da: mov    rbx,rdi
    0x2c5c8dd: lea    rsi,[rsp+0xc]
    0x2c5c8e2: mov    rdi,r14
    0x2c5c8e5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5c8ea: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2c5c8ef: mov    rdi,r14
    0x2c5c8f2: mov    rsi,rax
    0x2c5c8f5: call   1f551e0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass> const&)@plt>
    0x2c5c8fa: mov    DWORD PTR [rbx+0x8],eax
    0x2c5c8fd: lea    rsi,[rbx+0x110]
    0x2c5c904: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c908: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5c910: lea    rcx,[rsp+0x14]
    0x2c5c915: mov    rdi,r14
    0x2c5c918: mov    r8,rsi
    0x2c5c91b: call   1e0de60 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatPersonClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5c920: add    rbx,0xc
    0x2c5c924: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c928: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5c930: lea    rcx,[rsp+0x10]
    0x2c5c935: mov    rdi,r14
    0x2c5c938: mov    rsi,rbx
    0x2c5c93b: mov    r8,rbx
    0x2c5c93e: call   1ec6ed0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatPersonClassTypes, 64ul>&)@plt>
    0x2c5c943: mov    rax,r14
    0x2c5c946: add    rsp,0x18
    0x2c5c94a: pop    rbx
    0x2c5c94b: pop    r14
    0x2c5c94d: ret
    */
    throw "TODO: reconstruct 0x2c5c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionGreatWorkObjectTarget
// XP2 pending 0x2c5f470
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f470: push   rbx
    0x2c5f471: mov    rbx,rdi
    0x2c5f474: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f479: mov    rax,QWORD PTR [rip+0xebbc40]        # 3b1b0c0 <vtable for GameCore::Congress::ResolutionGreatWorkObjectTarget+0x32738>
    0x2c5f480: add    rax,0x10
    0x2c5f484: mov    QWORD PTR [rbx],rax
    0x2c5f487: add    rbx,0x110
    0x2c5f48e: mov    rdi,rbx
    0x2c5f491: pop    rbx
    0x2c5f492: jmp    1f9b130 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f470";
}
// XP2 pending 0x2c63460
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63460: mov    rax,QWORD PTR [rip+0xeb7c59]        # 3b1b0c0 <vtable for GameCore::Congress::ResolutionGreatWorkObjectTarget+0x32738>
    0x2c63467: add    rax,0x10
    0x2c6346b: mov    QWORD PTR [rdi],rax
    0x2c6346e: add    rdi,0x110
    0x2c63475: jmp    1e82260 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63460";
}
// XP2 pending 0x2c5bbd0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5bbd0: push   r14
    0x2c5bbd2: push   rbx
    0x2c5bbd3: push   rax
    0x2c5bbd4: mov    rbx,rsi
    0x2c5bbd7: mov    r14,rdi
    0x2c5bbda: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5bbdf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5bbe2: mov    rdi,rax
    0x2c5bbe5: call   1e357d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::Find(unsigned int) const@plt>
    0x2c5bbea: test   rax,rax
    0x2c5bbed: je     2c5bc04
    0x2c5bbef: mov    rdi,rax
    0x2c5bbf2: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5bbf7: mov    rdi,r14
    0x2c5bbfa: mov    rsi,rax
    0x2c5bbfd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5bc02: jmp    2c5bc0c
    0x2c5bc04: mov    rdi,r14
    0x2c5bc07: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5bc0c: mov    rax,r14
    0x2c5bc0f: add    rsp,0x8
    0x2c5bc13: pop    rbx
    0x2c5bc14: pop    r14
    0x2c5bc16: ret
    */
    throw "TODO: reconstruct 0x2c5bbd0";
}
// XP2 pending 0x2c5bd30
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5bd30: push   rbp
    0x2c5bd31: push   r15
    0x2c5bd33: push   r14
    0x2c5bd35: push   r13
    0x2c5bd37: push   r12
    0x2c5bd39: push   rbx
    0x2c5bd3a: push   rax
    0x2c5bd3b: mov    r14,rdx
    0x2c5bd3e: mov    ebp,esi
    0x2c5bd40: mov    rbx,rdi
    0x2c5bd43: mov    rdi,r14
    0x2c5bd46: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5bd4b: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5bd50: mov    r15,rax
    0x2c5bd53: add    rbx,0x110
    0x2c5bd5a: movsxd rsi,ebp
    0x2c5bd5d: mov    rdi,rbx
    0x2c5bd60: call   1e5e7b0 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5bd65: mov    rbp,rax
    0x2c5bd68: mov    rdi,rbp
    0x2c5bd6b: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5bd70: mov    rbx,rax
    0x2c5bd73: mov    rdi,rbp
    0x2c5bd76: call   1e0d1e0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5bd7b: mov    r12,rax
    0x2c5bd7e: cmp    rbx,r12
    0x2c5bd81: je     2c5bdce
    0x2c5bd83: mov    r13,rsp
    0x2c5bd86: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5bd90: mov    esi,DWORD PTR [rbx]
    0x2c5bd92: mov    rdi,r15
    0x2c5bd95: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5bd9a: test   rax,rax
    0x2c5bd9d: je     2c5bdc5
    0x2c5bd9f: mov    rdi,rax
    0x2c5bda2: call   1e21480 <GameCore::Definition::GreatWorkObjectType::GetGreatWorkObjectType() const@plt>
    0x2c5bda7: mov    rdi,r13
    0x2c5bdaa: mov    rsi,rax
    0x2c5bdad: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5bdb2: mov    rdi,r14
    0x2c5bdb5: mov    rsi,r13
    0x2c5bdb8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5bdbd: mov    rdi,r13
    0x2c5bdc0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bdc5: add    rbx,0x4
    0x2c5bdc9: cmp    r12,rbx
    0x2c5bdcc: jne    2c5bd90
    0x2c5bdce: add    rsp,0x8
    0x2c5bdd2: pop    rbx
    0x2c5bdd3: pop    r12
    0x2c5bdd5: pop    r13
    0x2c5bdd7: pop    r14
    0x2c5bdd9: pop    r15
    0x2c5bddb: pop    rbp
    0x2c5bddc: ret
    0x2c5bddd: mov    rbx,rax
    0x2c5bde0: mov    rdi,rsp
    0x2c5bde3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bde8: mov    rdi,rbx
    0x2c5bdeb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5bd30";
}
// XP2 pending 0x2c5bdf0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5bdf0: push   rbp
    0x2c5bdf1: push   r15
    0x2c5bdf3: push   r14
    0x2c5bdf5: push   r13
    0x2c5bdf7: push   r12
    0x2c5bdf9: push   rbx
    0x2c5bdfa: push   rax
    0x2c5bdfb: mov    r14,rdx
    0x2c5bdfe: mov    ebp,esi
    0x2c5be00: mov    rbx,rdi
    0x2c5be03: mov    rdi,r14
    0x2c5be06: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5be0b: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5be10: mov    r15,rax
    0x2c5be13: add    rbx,0x110
    0x2c5be1a: movsxd rsi,ebp
    0x2c5be1d: mov    rdi,rbx
    0x2c5be20: call   1e5e7b0 <Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5be25: mov    rbp,rax
    0x2c5be28: mov    rdi,rbp
    0x2c5be2b: call   1ea2820 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5be30: mov    rbx,rax
    0x2c5be33: mov    rdi,rbp
    0x2c5be36: call   1e0d1e0 <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5be3b: mov    r12,rax
    0x2c5be3e: cmp    rbx,r12
    0x2c5be41: je     2c5be8e
    0x2c5be43: mov    r13,rsp
    0x2c5be46: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5be50: mov    esi,DWORD PTR [rbx]
    0x2c5be52: mov    rdi,r15
    0x2c5be55: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5be5a: test   rax,rax
    0x2c5be5d: je     2c5be85
    0x2c5be5f: mov    rdi,rax
    0x2c5be62: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5be67: mov    rdi,r13
    0x2c5be6a: mov    rsi,rax
    0x2c5be6d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5be72: mov    rdi,r14
    0x2c5be75: mov    rsi,r13
    0x2c5be78: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5be7d: mov    rdi,r13
    0x2c5be80: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5be85: add    rbx,0x4
    0x2c5be89: cmp    r12,rbx
    0x2c5be8c: jne    2c5be50
    0x2c5be8e: add    rsp,0x8
    0x2c5be92: pop    rbx
    0x2c5be93: pop    r12
    0x2c5be95: pop    r13
    0x2c5be97: pop    r14
    0x2c5be99: pop    r15
    0x2c5be9b: pop    rbp
    0x2c5be9c: ret
    0x2c5be9d: mov    rbx,rax
    0x2c5bea0: mov    rdi,rsp
    0x2c5bea3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5bea8: mov    rdi,rbx
    0x2c5beab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5bdf0";
}
// XP2 pending 0x2c5c060
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5c060: push   r15
    0x2c5c062: push   r14
    0x2c5c064: push   r13
    0x2c5c066: push   r12
    0x2c5c068: push   rbx
    0x2c5c069: mov    r14,rsi
    0x2c5c06c: mov    r12,rdi
    0x2c5c06f: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c074: mov    r15,rax
    0x2c5c077: add    r12,0xc
    0x2c5c07b: mov    rdi,r12
    0x2c5c07e: call   1e59cd0 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::size() const@plt>
    0x2c5c083: test   eax,eax
    0x2c5c085: je     2c5c106
    0x2c5c087: xor    ebx,ebx
    0x2c5c089: nop    DWORD PTR [rax+0x0]
    0x2c5c090: mov    rdi,r12
    0x2c5c093: mov    rsi,rbx
    0x2c5c096: call   1e5b480 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c09b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5c09e: je     2c5c0e0
    0x2c5c0a0: mov    rdi,r12
    0x2c5c0a3: mov    rsi,rbx
    0x2c5c0a6: call   1e5b480 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5c0ab: mov    esi,DWORD PTR [rax]
    0x2c5c0ad: mov    rdi,r15
    0x2c5c0b0: call   1e2c880 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType>::At(unsigned int) const@plt>
    0x2c5c0b5: test   rax,rax
    0x2c5c0b8: je     2c5c0e0
    0x2c5c0ba: mov    rdi,rax
    0x2c5c0bd: call   1eb98c0 <GameCore::Definition::GreatWorkObjectType::GetName() const@plt>
    0x2c5c0c2: mov    r13,rax
    0x2c5c0c5: mov    rdi,r14
    0x2c5c0c8: mov    rsi,rbx
    0x2c5c0cb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c0d0: mov    rdi,rax
    0x2c5c0d3: mov    rsi,r13
    0x2c5c0d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5c0db: jmp    2c5c0f3
    0x2c5c0dd: nop    DWORD PTR [rax]
    0x2c5c0e0: mov    rdi,r14
    0x2c5c0e3: mov    rsi,rbx
    0x2c5c0e6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5c0eb: mov    rdi,rax
    0x2c5c0ee: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5c0f3: add    rbx,0x1
    0x2c5c0f7: mov    rdi,r12
    0x2c5c0fa: call   1e59cd0 <Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>::size() const@plt>
    0x2c5c0ff: mov    eax,eax
    0x2c5c101: cmp    rbx,rax
    0x2c5c104: jb     2c5c090
    0x2c5c106: pop    rbx
    0x2c5c107: pop    r12
    0x2c5c109: pop    r13
    0x2c5c10b: pop    r14
    0x2c5c10d: pop    r15
    0x2c5c10f: ret
    */
    throw "TODO: reconstruct 0x2c5c060";
}
// XP2 pending 0x2c5c180
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5c180: push   rbp
    0x2c5c181: push   r14
    0x2c5c183: push   rbx
    0x2c5c184: sub    rsp,0x10
    0x2c5c188: mov    rbx,rsi
    0x2c5c18b: mov    r14,rdi
    0x2c5c18e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5c196: lea    rsi,[rsp+0xc]
    0x2c5c19b: mov    rdi,rbx
    0x2c5c19e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5c1a3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5c1a7: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c1ac: mov    rdi,rbx
    0x2c5c1af: mov    esi,ebp
    0x2c5c1b1: mov    rdx,rax
    0x2c5c1b4: call   1fb4b90 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x2c5c1b9: lea    rsi,[r14+0x110]
    0x2c5c1c0: mov    rdi,rbx
    0x2c5c1c3: call   1e46900 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5c1c8: lea    rsi,[r14+0xc]
    0x2c5c1cc: mov    rdi,rbx
    0x2c5c1cf: call   1f22890 <Serialization::OStream& Serialization::operator<< <GameCore::GreatWorkObjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul> const&)@plt>
    0x2c5c1d4: mov    rax,rbx
    0x2c5c1d7: add    rsp,0x10
    0x2c5c1db: pop    rbx
    0x2c5c1dc: pop    r14
    0x2c5c1de: pop    rbp
    0x2c5c1df: ret
    */
    throw "TODO: reconstruct 0x2c5c180";
}
// XP2 pending 0x2c5c1e0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5c1e0: push   r14
    0x2c5c1e2: push   rbx
    0x2c5c1e3: sub    rsp,0x18
    0x2c5c1e7: mov    r14,rsi
    0x2c5c1ea: mov    rbx,rdi
    0x2c5c1ed: lea    rsi,[rsp+0xc]
    0x2c5c1f2: mov    rdi,r14
    0x2c5c1f5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5c1fa: call   1e72310 <GameCore::Definitions::GetGreatWorkObjectTypeDefinitions()@plt>
    0x2c5c1ff: mov    rdi,r14
    0x2c5c202: mov    rsi,rax
    0x2c5c205: call   1eeb5c0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWorkObjectType> const&)@plt>
    0x2c5c20a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5c20d: lea    rsi,[rbx+0x110]
    0x2c5c214: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c218: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5c220: lea    rcx,[rsp+0x14]
    0x2c5c225: mov    rdi,r14
    0x2c5c228: mov    r8,rsi
    0x2c5c22b: call   1e16e00 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::GreatWorkObjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5c230: add    rbx,0xc
    0x2c5c234: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5c238: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5c240: lea    rcx,[rsp+0x10]
    0x2c5c245: mov    rdi,r14
    0x2c5c248: mov    rsi,rbx
    0x2c5c24b: mov    r8,rbx
    0x2c5c24e: call   1f1e100 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::GreatWorkObjectTypes, 64ul>&)@plt>
    0x2c5c253: mov    rax,r14
    0x2c5c256: add    rsp,0x18
    0x2c5c25a: pop    rbx
    0x2c5c25b: pop    r14
    0x2c5c25d: ret
    */
    throw "TODO: reconstruct 0x2c5c1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionMinorCivBonusTarget
// XP2 pending 0x2c5f4d0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f4d0: push   rbx
    0x2c5f4d1: mov    rbx,rdi
    0x2c5f4d4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f4d9: mov    rax,QWORD PTR [rip+0xea96a8]        # 3b08b88 <vtable for GameCore::Congress::ResolutionMinorCivBonusTarget+0x1fec0>
    0x2c5f4e0: add    rax,0x10
    0x2c5f4e4: mov    QWORD PTR [rbx],rax
    0x2c5f4e7: add    rbx,0x110
    0x2c5f4ee: mov    rdi,rbx
    0x2c5f4f1: pop    rbx
    0x2c5f4f2: jmp    1e0b220 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f4d0";
}
// XP2 pending 0x2c636e0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c636e0: mov    rax,QWORD PTR [rip+0xea54a1]        # 3b08b88 <vtable for GameCore::Congress::ResolutionMinorCivBonusTarget+0x1fec0>
    0x2c636e7: add    rax,0x10
    0x2c636eb: mov    QWORD PTR [rdi],rax
    0x2c636ee: add    rdi,0x110
    0x2c636f5: jmp    1efca00 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c636e0";
}
// XP2 pending 0x2c5c9b0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5c9b0: push   r14
    0x2c5c9b2: push   rbx
    0x2c5c9b3: push   rax
    0x2c5c9b4: mov    rbx,rsi
    0x2c5c9b7: mov    r14,rdi
    0x2c5c9ba: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5c9bf: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5c9c2: mov    rdi,rax
    0x2c5c9c5: call   1e3e090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::Find(unsigned int) const@plt>
    0x2c5c9ca: test   rax,rax
    0x2c5c9cd: je     2c5c9e4
    0x2c5c9cf: mov    rdi,rax
    0x2c5c9d2: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5c9d7: mov    rdi,r14
    0x2c5c9da: mov    rsi,rax
    0x2c5c9dd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5c9e2: jmp    2c5c9ec
    0x2c5c9e4: mov    rdi,r14
    0x2c5c9e7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5c9ec: mov    rax,r14
    0x2c5c9ef: add    rsp,0x8
    0x2c5c9f3: pop    rbx
    0x2c5c9f4: pop    r14
    0x2c5c9f6: ret
    */
    throw "TODO: reconstruct 0x2c5c9b0";
}
// XP2 pending 0x2c5cb10
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5cb10: push   rbp
    0x2c5cb11: push   r15
    0x2c5cb13: push   r14
    0x2c5cb15: push   r13
    0x2c5cb17: push   r12
    0x2c5cb19: push   rbx
    0x2c5cb1a: push   rax
    0x2c5cb1b: mov    r14,rdx
    0x2c5cb1e: mov    ebp,esi
    0x2c5cb20: mov    rbx,rdi
    0x2c5cb23: mov    rdi,r14
    0x2c5cb26: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5cb2b: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cb30: mov    r15,rax
    0x2c5cb33: add    rbx,0x110
    0x2c5cb3a: movsxd rsi,ebp
    0x2c5cb3d: mov    rdi,rbx
    0x2c5cb40: call   1edca60 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5cb45: mov    rbp,rax
    0x2c5cb48: mov    rdi,rbp
    0x2c5cb4b: call   1ea1480 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5cb50: mov    rbx,rax
    0x2c5cb53: mov    rdi,rbp
    0x2c5cb56: call   1fb33b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5cb5b: mov    r12,rax
    0x2c5cb5e: cmp    rbx,r12
    0x2c5cb61: je     2c5cbae
    0x2c5cb63: mov    r13,rsp
    0x2c5cb66: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5cb70: mov    esi,DWORD PTR [rbx]
    0x2c5cb72: mov    rdi,r15
    0x2c5cb75: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5cb7a: test   rax,rax
    0x2c5cb7d: je     2c5cba5
    0x2c5cb7f: mov    rdi,rax
    0x2c5cb82: call   1e925f0 <GameCore::Definition::MinorCivBonus::GetMinorCivBonusType() const@plt>
    0x2c5cb87: mov    rdi,r13
    0x2c5cb8a: mov    rsi,rax
    0x2c5cb8d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5cb92: mov    rdi,r14
    0x2c5cb95: mov    rsi,r13
    0x2c5cb98: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5cb9d: mov    rdi,r13
    0x2c5cba0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cba5: add    rbx,0x4
    0x2c5cba9: cmp    r12,rbx
    0x2c5cbac: jne    2c5cb70
    0x2c5cbae: add    rsp,0x8
    0x2c5cbb2: pop    rbx
    0x2c5cbb3: pop    r12
    0x2c5cbb5: pop    r13
    0x2c5cbb7: pop    r14
    0x2c5cbb9: pop    r15
    0x2c5cbbb: pop    rbp
    0x2c5cbbc: ret
    0x2c5cbbd: mov    rbx,rax
    0x2c5cbc0: mov    rdi,rsp
    0x2c5cbc3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cbc8: mov    rdi,rbx
    0x2c5cbcb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5cb10";
}
// XP2 pending 0x2c5cbd0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5cbd0: push   rbp
    0x2c5cbd1: push   r15
    0x2c5cbd3: push   r14
    0x2c5cbd5: push   r13
    0x2c5cbd7: push   r12
    0x2c5cbd9: push   rbx
    0x2c5cbda: push   rax
    0x2c5cbdb: mov    r14,rdx
    0x2c5cbde: mov    ebp,esi
    0x2c5cbe0: mov    rbx,rdi
    0x2c5cbe3: mov    rdi,r14
    0x2c5cbe6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5cbeb: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cbf0: mov    r15,rax
    0x2c5cbf3: add    rbx,0x110
    0x2c5cbfa: movsxd rsi,ebp
    0x2c5cbfd: mov    rdi,rbx
    0x2c5cc00: call   1edca60 <Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5cc05: mov    rbp,rax
    0x2c5cc08: mov    rdi,rbp
    0x2c5cc0b: call   1ea1480 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5cc10: mov    rbx,rax
    0x2c5cc13: mov    rdi,rbp
    0x2c5cc16: call   1fb33b0 <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5cc1b: mov    r12,rax
    0x2c5cc1e: cmp    rbx,r12
    0x2c5cc21: je     2c5cc6e
    0x2c5cc23: mov    r13,rsp
    0x2c5cc26: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5cc30: mov    esi,DWORD PTR [rbx]
    0x2c5cc32: mov    rdi,r15
    0x2c5cc35: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5cc3a: test   rax,rax
    0x2c5cc3d: je     2c5cc65
    0x2c5cc3f: mov    rdi,rax
    0x2c5cc42: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5cc47: mov    rdi,r13
    0x2c5cc4a: mov    rsi,rax
    0x2c5cc4d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5cc52: mov    rdi,r14
    0x2c5cc55: mov    rsi,r13
    0x2c5cc58: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5cc5d: mov    rdi,r13
    0x2c5cc60: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cc65: add    rbx,0x4
    0x2c5cc69: cmp    r12,rbx
    0x2c5cc6c: jne    2c5cc30
    0x2c5cc6e: add    rsp,0x8
    0x2c5cc72: pop    rbx
    0x2c5cc73: pop    r12
    0x2c5cc75: pop    r13
    0x2c5cc77: pop    r14
    0x2c5cc79: pop    r15
    0x2c5cc7b: pop    rbp
    0x2c5cc7c: ret
    0x2c5cc7d: mov    rbx,rax
    0x2c5cc80: mov    rdi,rsp
    0x2c5cc83: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5cc88: mov    rdi,rbx
    0x2c5cc8b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5cbd0";
}
// XP2 pending 0x2c5ce40
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5ce40: push   r15
    0x2c5ce42: push   r14
    0x2c5ce44: push   r13
    0x2c5ce46: push   r12
    0x2c5ce48: push   rbx
    0x2c5ce49: mov    r14,rsi
    0x2c5ce4c: mov    r12,rdi
    0x2c5ce4f: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5ce54: mov    r15,rax
    0x2c5ce57: add    r12,0xc
    0x2c5ce5b: mov    rdi,r12
    0x2c5ce5e: call   1f35140 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::size() const@plt>
    0x2c5ce63: test   eax,eax
    0x2c5ce65: je     2c5cee6
    0x2c5ce67: xor    ebx,ebx
    0x2c5ce69: nop    DWORD PTR [rax+0x0]
    0x2c5ce70: mov    rdi,r12
    0x2c5ce73: mov    rsi,rbx
    0x2c5ce76: call   1e9b6b0 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ce7b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5ce7e: je     2c5cec0
    0x2c5ce80: mov    rdi,r12
    0x2c5ce83: mov    rsi,rbx
    0x2c5ce86: call   1e9b6b0 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5ce8b: mov    esi,DWORD PTR [rax]
    0x2c5ce8d: mov    rdi,r15
    0x2c5ce90: call   1f1ee50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus>::At(unsigned int) const@plt>
    0x2c5ce95: test   rax,rax
    0x2c5ce98: je     2c5cec0
    0x2c5ce9a: mov    rdi,rax
    0x2c5ce9d: call   1e25ea0 <GameCore::Definition::MinorCivBonus::GetName() const@plt>
    0x2c5cea2: mov    r13,rax
    0x2c5cea5: mov    rdi,r14
    0x2c5cea8: mov    rsi,rbx
    0x2c5ceab: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ceb0: mov    rdi,rax
    0x2c5ceb3: mov    rsi,r13
    0x2c5ceb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5cebb: jmp    2c5ced3
    0x2c5cebd: nop    DWORD PTR [rax]
    0x2c5cec0: mov    rdi,r14
    0x2c5cec3: mov    rsi,rbx
    0x2c5cec6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5cecb: mov    rdi,rax
    0x2c5cece: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ced3: add    rbx,0x1
    0x2c5ced7: mov    rdi,r12
    0x2c5ceda: call   1f35140 <Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>::size() const@plt>
    0x2c5cedf: mov    eax,eax
    0x2c5cee1: cmp    rbx,rax
    0x2c5cee4: jb     2c5ce70
    0x2c5cee6: pop    rbx
    0x2c5cee7: pop    r12
    0x2c5cee9: pop    r13
    0x2c5ceeb: pop    r14
    0x2c5ceed: pop    r15
    0x2c5ceef: ret
    */
    throw "TODO: reconstruct 0x2c5ce40";
}
// XP2 pending 0x2c5cf60
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5cf60: push   rbp
    0x2c5cf61: push   r14
    0x2c5cf63: push   rbx
    0x2c5cf64: sub    rsp,0x10
    0x2c5cf68: mov    rbx,rsi
    0x2c5cf6b: mov    r14,rdi
    0x2c5cf6e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5cf76: lea    rsi,[rsp+0xc]
    0x2c5cf7b: mov    rdi,rbx
    0x2c5cf7e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5cf83: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5cf87: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cf8c: mov    rdi,rbx
    0x2c5cf8f: mov    esi,ebp
    0x2c5cf91: mov    rdx,rax
    0x2c5cf94: call   1f0b6e0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> const&)@plt>
    0x2c5cf99: lea    rsi,[r14+0x110]
    0x2c5cfa0: mov    rdi,rbx
    0x2c5cfa3: call   1fb2980 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5cfa8: lea    rsi,[r14+0xc]
    0x2c5cfac: mov    rdi,rbx
    0x2c5cfaf: call   1ea8b20 <Serialization::OStream& Serialization::operator<< <GameCore::MinorCivBonusTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul> const&)@plt>
    0x2c5cfb4: mov    rax,rbx
    0x2c5cfb7: add    rsp,0x10
    0x2c5cfbb: pop    rbx
    0x2c5cfbc: pop    r14
    0x2c5cfbe: pop    rbp
    0x2c5cfbf: ret
    */
    throw "TODO: reconstruct 0x2c5cf60";
}
// XP2 pending 0x2c5cfc0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5cfc0: push   r14
    0x2c5cfc2: push   rbx
    0x2c5cfc3: sub    rsp,0x18
    0x2c5cfc7: mov    r14,rsi
    0x2c5cfca: mov    rbx,rdi
    0x2c5cfcd: lea    rsi,[rsp+0xc]
    0x2c5cfd2: mov    rdi,r14
    0x2c5cfd5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5cfda: call   1e21ee0 <GameCore::Definitions::GetMinorCivBonusDefinitions()@plt>
    0x2c5cfdf: mov    rdi,r14
    0x2c5cfe2: mov    rsi,rax
    0x2c5cfe5: call   1fa9550 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::MinorCivBonus> const&)@plt>
    0x2c5cfea: mov    DWORD PTR [rbx+0x8],eax
    0x2c5cfed: lea    rsi,[rbx+0x110]
    0x2c5cff4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5cff8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5d000: lea    rcx,[rsp+0x14]
    0x2c5d005: mov    rdi,r14
    0x2c5d008: mov    r8,rsi
    0x2c5d00b: call   1f988f0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::MinorCivBonusTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5d010: add    rbx,0xc
    0x2c5d014: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5d018: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5d020: lea    rcx,[rsp+0x10]
    0x2c5d025: mov    rdi,r14
    0x2c5d028: mov    rsi,rbx
    0x2c5d02b: mov    r8,rbx
    0x2c5d02e: call   1f8aa50 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::MinorCivBonusTypes, 64ul>&)@plt>
    0x2c5d033: mov    rax,r14
    0x2c5d036: add    rsp,0x18
    0x2c5d03a: pop    rbx
    0x2c5d03b: pop    r14
    0x2c5d03d: ret
    */
    throw "TODO: reconstruct 0x2c5cfc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPlayerTarget
// XP2 pending 0x2c5f2f0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f2f0: push   rbx
    0x2c5f2f1: mov    rbx,rdi
    0x2c5f2f4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f2f9: mov    rax,QWORD PTR [rip+0xeb3c20]        # 3b12f20 <vtable for GameCore::Congress::ResolutionPlayerTarget+0x2b2a0>
    0x2c5f300: add    rax,0x10
    0x2c5f304: mov    QWORD PTR [rbx],rax
    0x2c5f307: add    rbx,0x110
    0x2c5f30e: mov    rdi,rbx
    0x2c5f311: pop    rbx
    0x2c5f312: jmp    1f0b300 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f2f0";
}
// XP2 pending 0x2c62a60
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c62a60: mov    rax,QWORD PTR [rip+0xeb04b9]        # 3b12f20 <vtable for GameCore::Congress::ResolutionPlayerTarget+0x2b2a0>
    0x2c62a67: add    rax,0x10
    0x2c62a6b: mov    QWORD PTR [rdi],rax
    0x2c62a6e: add    rdi,0x110
    0x2c62a75: jmp    1ed4340 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c62a60";
}
// XP2 pending 0x2c584f0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c584f0: push   rbx
    0x2c584f1: sub    rsp,0x20
    0x2c584f5: mov    rbx,rdi
    0x2c584f8: mov    esi,DWORD PTR [rsi+0x8]
    0x2c584fb: lea    rdi,[rsp+0x8]
    0x2c58500: call   1e974c0 <std::__1::to_string(int)@plt>
    0x2c58505: test   BYTE PTR [rsp+0x8],0x1
    0x2c5850a: lea    rsi,[rsp+0x9]
    0x2c5850f: cmovne rsi,QWORD PTR [rsp+0x18]
    0x2c58515: mov    rdi,rbx
    0x2c58518: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5851d: lea    rdi,[rsp+0x8]
    0x2c58522: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2c58527: mov    rax,rbx
    0x2c5852a: add    rsp,0x20
    0x2c5852e: pop    rbx
    0x2c5852f: ret
    0x2c58530: mov    rbx,rax
    0x2c58533: lea    rdi,[rsp+0x8]
    0x2c58538: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2c5853d: mov    rdi,rbx
    0x2c58540: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c584f0";
}
// XP2 pending 0x2c58620
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c58620: push   rbp
    0x2c58621: push   r15
    0x2c58623: push   r14
    0x2c58625: push   r12
    0x2c58627: push   rbx
    0x2c58628: sub    rsp,0x10
    0x2c5862c: mov    r14,rdx
    0x2c5862f: mov    ebp,esi
    0x2c58631: mov    rbx,rdi
    0x2c58634: mov    rdi,r14
    0x2c58637: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5863c: add    rbx,0x110
    0x2c58643: movsxd rsi,ebp
    0x2c58646: mov    rdi,rbx
    0x2c58649: call   1e9eda0 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5864e: mov    rbp,rax
    0x2c58651: mov    rdi,rbp
    0x2c58654: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58659: mov    rbx,rax
    0x2c5865c: mov    rdi,rbp
    0x2c5865f: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58664: mov    r15,rax
    0x2c58667: cmp    rbx,r15
    0x2c5866a: je     2c586b6
    0x2c5866c: lea    r12,[rsp+0x8]
    0x2c58671: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58680: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2c58685: mov    esi,DWORD PTR [rbx]
    0x2c58687: mov    rdi,rax
    0x2c5868a: call   1ee6e10 <GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes) const@plt>
    0x2c5868f: mov    rdi,r12
    0x2c58692: mov    rsi,rax
    0x2c58695: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5869a: mov    rdi,r14
    0x2c5869d: mov    rsi,r12
    0x2c586a0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c586a5: mov    rdi,r12
    0x2c586a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c586ad: add    rbx,0x4
    0x2c586b1: cmp    r15,rbx
    0x2c586b4: jne    2c58680
    0x2c586b6: add    rsp,0x10
    0x2c586ba: pop    rbx
    0x2c586bb: pop    r12
    0x2c586bd: pop    r14
    0x2c586bf: pop    r15
    0x2c586c1: pop    rbp
    0x2c586c2: ret
    0x2c586c3: mov    rbx,rax
    0x2c586c6: lea    rdi,[rsp+0x8]
    0x2c586cb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c586d0: mov    rdi,rbx
    0x2c586d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c58620";
}
// XP2 pending 0x2c586e0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c586e0: push   rbp
    0x2c586e1: push   r15
    0x2c586e3: push   r14
    0x2c586e5: push   r13
    0x2c586e7: push   r12
    0x2c586e9: push   rbx
    0x2c586ea: push   rax
    0x2c586eb: mov    r14,rdx
    0x2c586ee: mov    ebp,esi
    0x2c586f0: mov    rbx,rdi
    0x2c586f3: mov    rdi,r14
    0x2c586f6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c586fb: add    rbx,0x110
    0x2c58702: movsxd rsi,ebp
    0x2c58705: mov    rdi,rbx
    0x2c58708: call   1e9eda0 <Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5870d: mov    rbp,rax
    0x2c58710: mov    rdi,rbp
    0x2c58713: call   1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58718: mov    rbx,rax
    0x2c5871b: mov    rdi,rbp
    0x2c5871e: call   1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58723: mov    r15,rax
    0x2c58726: cmp    rbx,r15
    0x2c58729: je     2c58773
    0x2c5872b: mov    r12,rsp
    0x2c5872e: lea    r13,[rip+0x2bf309]        # 2f17a3e <typeinfo name for GameCore::City::Commands::Destroy+0x9e>
    0x2c58735: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58740: mov    rdi,r12
    0x2c58743: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58748: mov    edx,DWORD PTR [rbx]
    0x2c5874a: xor    eax,eax
    0x2c5874c: mov    rdi,r12
    0x2c5874f: mov    rsi,r13
    0x2c58752: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c58757: mov    rdi,r14
    0x2c5875a: mov    rsi,r12
    0x2c5875d: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c58762: mov    rdi,r12
    0x2c58765: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5876a: add    rbx,0x4
    0x2c5876e: cmp    r15,rbx
    0x2c58771: jne    2c58740
    0x2c58773: add    rsp,0x8
    0x2c58777: pop    rbx
    0x2c58778: pop    r12
    0x2c5877a: pop    r13
    0x2c5877c: pop    r14
    0x2c5877e: pop    r15
    0x2c58780: pop    rbp
    0x2c58781: ret
    0x2c58782: mov    rbx,rax
    0x2c58785: mov    rdi,rsp
    0x2c58788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5878d: mov    rdi,rbx
    0x2c58790: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c586e0";
}
// XP2 pending 0x2c58910
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c58910: push   r15
    0x2c58912: push   r14
    0x2c58914: push   r13
    0x2c58916: push   r12
    0x2c58918: push   rbx
    0x2c58919: sub    rsp,0x10
    0x2c5891d: mov    r14,rsi
    0x2c58920: mov    r13,rdi
    0x2c58923: add    r13,0xc
    0x2c58927: mov    rdi,r13
    0x2c5892a: call   1e5c520 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::size() const@plt>
    0x2c5892f: test   eax,eax
    0x2c58931: je     2c589da
    0x2c58937: lea    r15,[rsp+0x8]
    0x2c5893c: lea    r12,[rip+0x2bf0fb]        # 2f17a3e <typeinfo name for GameCore::City::Commands::Destroy+0x9e>
    0x2c58943: xor    ebx,ebx
    0x2c58945: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58950: mov    rdi,r13
    0x2c58953: mov    rsi,rbx
    0x2c58956: call   1e56d30 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5895b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5895e: je     2c589b0
    0x2c58960: mov    rdi,r15
    0x2c58963: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58968: mov    rdi,r13
    0x2c5896b: mov    rsi,rbx
    0x2c5896e: call   1e56d30 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c58973: mov    edx,DWORD PTR [rax]
    0x2c58975: xor    eax,eax
    0x2c58977: mov    rdi,r15
    0x2c5897a: mov    rsi,r12
    0x2c5897d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2c58982: mov    rdi,r14
    0x2c58985: mov    rsi,rbx
    0x2c58988: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5898d: mov    rdi,rax
    0x2c58990: mov    rsi,r15
    0x2c58993: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2c58998: mov    rdi,r15
    0x2c5899b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c589a0: jmp    2c589c3
    0x2c589a2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c589b0: mov    rdi,r14
    0x2c589b3: mov    rsi,rbx
    0x2c589b6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c589bb: mov    rdi,rax
    0x2c589be: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c589c3: add    rbx,0x1
    0x2c589c7: mov    rdi,r13
    0x2c589ca: call   1e5c520 <Types::StaticArray<GameCore::PlayerTypes, 64ul>::size() const@plt>
    0x2c589cf: mov    eax,eax
    0x2c589d1: cmp    rbx,rax
    0x2c589d4: jb     2c58950
    0x2c589da: add    rsp,0x10
    0x2c589de: pop    rbx
    0x2c589df: pop    r12
    0x2c589e1: pop    r13
    0x2c589e3: pop    r14
    0x2c589e5: pop    r15
    0x2c589e7: ret
    0x2c589e8: mov    rbx,rax
    0x2c589eb: lea    rdi,[rsp+0x8]
    0x2c589f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c589f5: mov    rdi,rbx
    0x2c589f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c58910";
}
// XP2 pending 0x2c58a60
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c58a60: push   r14
    0x2c58a62: push   rbx
    0x2c58a63: push   rax
    0x2c58a64: mov    rbx,rsi
    0x2c58a67: mov    r14,rdi
    0x2c58a6a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c58a72: lea    rsi,[rsp+0x4]
    0x2c58a77: mov    rdi,rbx
    0x2c58a7a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c58a7f: lea    rsi,[r14+0x8]
    0x2c58a83: mov    rdi,rbx
    0x2c58a86: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x2c58a8b: lea    rsi,[r14+0x110]
    0x2c58a92: mov    rdi,rbx
    0x2c58a95: call   1f7ca70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c58a9a: lea    rsi,[r14+0xc]
    0x2c58a9e: mov    rdi,rbx
    0x2c58aa1: call   1e23ec0 <Serialization::OStream& Serialization::operator<< <GameCore::PlayerTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul> const&)@plt>
    0x2c58aa6: mov    rax,rbx
    0x2c58aa9: add    rsp,0x8
    0x2c58aad: pop    rbx
    0x2c58aae: pop    r14
    0x2c58ab0: ret
    */
    throw "TODO: reconstruct 0x2c58a60";
}
// XP2 pending 0x2c58ac0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c58ac0: push   r14
    0x2c58ac2: push   rbx
    0x2c58ac3: push   rax
    0x2c58ac4: mov    r14,rsi
    0x2c58ac7: mov    rbx,rdi
    0x2c58aca: lea    rsi,[rsp+0x4]
    0x2c58acf: mov    rdi,r14
    0x2c58ad2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c58ad7: lea    rsi,[rbx+0x8]
    0x2c58adb: mov    rdi,r14
    0x2c58ade: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x2c58ae3: lea    rsi,[rbx+0x110]
    0x2c58aea: mov    rdi,r14
    0x2c58aed: call   1ef37b0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c58af2: add    rbx,0xc
    0x2c58af6: mov    edx,DWORD PTR [rsp+0x4]
    0x2c58afa: mov    DWORD PTR [rsp],0x2
    0x2c58b01: mov    rcx,rsp
    0x2c58b04: mov    rdi,r14
    0x2c58b07: mov    rsi,rbx
    0x2c58b0a: mov    r8,rbx
    0x2c58b0d: call   1f8dcf0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PlayerTypes, 64ul>, Types::StaticArray<GameCore::PlayerTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PlayerTypes, 64ul>&)@plt>
    0x2c58b12: mov    rax,r14
    0x2c58b15: add    rsp,0x8
    0x2c58b19: pop    rbx
    0x2c58b1a: pop    r14
    0x2c58b1c: ret
    */
    throw "TODO: reconstruct 0x2c58ac0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionPolicyTarget
// XP2 pending 0x2c5f3e0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f3e0: push   rbx
    0x2c5f3e1: mov    rbx,rdi
    0x2c5f3e4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f3e9: mov    rax,QWORD PTR [rip+0xeb47a0]        # 3b13b90 <vtable for GameCore::Congress::ResolutionPolicyTarget+0x2b6e8>
    0x2c5f3f0: add    rax,0x10
    0x2c5f3f4: mov    QWORD PTR [rbx],rax
    0x2c5f3f7: add    rbx,0x110
    0x2c5f3fe: mov    rdi,rbx
    0x2c5f401: pop    rbx
    0x2c5f402: jmp    1eac0f0 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f3e0";
}
// XP2 pending 0x2c630a0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c630a0: mov    rax,QWORD PTR [rip+0xeb0ae9]        # 3b13b90 <vtable for GameCore::Congress::ResolutionPolicyTarget+0x2b6e8>
    0x2c630a7: add    rax,0x10
    0x2c630ab: mov    QWORD PTR [rdi],rax
    0x2c630ae: add    rdi,0x110
    0x2c630b5: jmp    1e8b690 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c630a0";
}
// XP2 pending 0x2c5a700
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5a700: push   r14
    0x2c5a702: push   rbx
    0x2c5a703: push   rax
    0x2c5a704: mov    rbx,rsi
    0x2c5a707: mov    r14,rdi
    0x2c5a70a: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a70f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5a712: mov    rdi,rax
    0x2c5a715: call   1eec9c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::Find(unsigned int) const@plt>
    0x2c5a71a: test   rax,rax
    0x2c5a71d: je     2c5a734
    0x2c5a71f: mov    rdi,rax
    0x2c5a722: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5a727: mov    rdi,r14
    0x2c5a72a: mov    rsi,rax
    0x2c5a72d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a732: jmp    2c5a73c
    0x2c5a734: mov    rdi,r14
    0x2c5a737: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5a73c: mov    rax,r14
    0x2c5a73f: add    rsp,0x8
    0x2c5a743: pop    rbx
    0x2c5a744: pop    r14
    0x2c5a746: ret
    */
    throw "TODO: reconstruct 0x2c5a700";
}
// XP2 pending 0x2c5a860
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5a860: push   rbp
    0x2c5a861: push   r15
    0x2c5a863: push   r14
    0x2c5a865: push   r13
    0x2c5a867: push   r12
    0x2c5a869: push   rbx
    0x2c5a86a: push   rax
    0x2c5a86b: mov    r14,rdx
    0x2c5a86e: mov    ebp,esi
    0x2c5a870: mov    rbx,rdi
    0x2c5a873: mov    rdi,r14
    0x2c5a876: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a87b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a880: mov    r15,rax
    0x2c5a883: add    rbx,0x110
    0x2c5a88a: movsxd rsi,ebp
    0x2c5a88d: mov    rdi,rbx
    0x2c5a890: call   1e89d90 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a895: mov    rbp,rax
    0x2c5a898: mov    rdi,rbp
    0x2c5a89b: call   1e057b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a8a0: mov    rbx,rax
    0x2c5a8a3: mov    rdi,rbp
    0x2c5a8a6: call   1ea2830 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a8ab: mov    r12,rax
    0x2c5a8ae: cmp    rbx,r12
    0x2c5a8b1: je     2c5a8fe
    0x2c5a8b3: mov    r13,rsp
    0x2c5a8b6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a8c0: mov    esi,DWORD PTR [rbx]
    0x2c5a8c2: mov    rdi,r15
    0x2c5a8c5: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5a8ca: test   rax,rax
    0x2c5a8cd: je     2c5a8f5
    0x2c5a8cf: mov    rdi,rax
    0x2c5a8d2: call   1ed1190 <GameCore::Definition::Policy::GetPolicyType() const@plt>
    0x2c5a8d7: mov    rdi,r13
    0x2c5a8da: mov    rsi,rax
    0x2c5a8dd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a8e2: mov    rdi,r14
    0x2c5a8e5: mov    rsi,r13
    0x2c5a8e8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a8ed: mov    rdi,r13
    0x2c5a8f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a8f5: add    rbx,0x4
    0x2c5a8f9: cmp    r12,rbx
    0x2c5a8fc: jne    2c5a8c0
    0x2c5a8fe: add    rsp,0x8
    0x2c5a902: pop    rbx
    0x2c5a903: pop    r12
    0x2c5a905: pop    r13
    0x2c5a907: pop    r14
    0x2c5a909: pop    r15
    0x2c5a90b: pop    rbp
    0x2c5a90c: ret
    0x2c5a90d: mov    rbx,rax
    0x2c5a910: mov    rdi,rsp
    0x2c5a913: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a918: mov    rdi,rbx
    0x2c5a91b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5a860";
}
// XP2 pending 0x2c5a920
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5a920: push   rbp
    0x2c5a921: push   r15
    0x2c5a923: push   r14
    0x2c5a925: push   r13
    0x2c5a927: push   r12
    0x2c5a929: push   rbx
    0x2c5a92a: push   rax
    0x2c5a92b: mov    r14,rdx
    0x2c5a92e: mov    ebp,esi
    0x2c5a930: mov    rbx,rdi
    0x2c5a933: mov    rdi,r14
    0x2c5a936: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5a93b: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5a940: mov    r15,rax
    0x2c5a943: add    rbx,0x110
    0x2c5a94a: movsxd rsi,ebp
    0x2c5a94d: mov    rdi,rbx
    0x2c5a950: call   1e89d90 <Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5a955: mov    rbp,rax
    0x2c5a958: mov    rdi,rbp
    0x2c5a95b: call   1e057b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5a960: mov    rbx,rax
    0x2c5a963: mov    rdi,rbp
    0x2c5a966: call   1ea2830 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5a96b: mov    r12,rax
    0x2c5a96e: cmp    rbx,r12
    0x2c5a971: je     2c5a9be
    0x2c5a973: mov    r13,rsp
    0x2c5a976: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5a980: mov    esi,DWORD PTR [rbx]
    0x2c5a982: mov    rdi,r15
    0x2c5a985: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5a98a: test   rax,rax
    0x2c5a98d: je     2c5a9b5
    0x2c5a98f: mov    rdi,rax
    0x2c5a992: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5a997: mov    rdi,r13
    0x2c5a99a: mov    rsi,rax
    0x2c5a99d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5a9a2: mov    rdi,r14
    0x2c5a9a5: mov    rsi,r13
    0x2c5a9a8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5a9ad: mov    rdi,r13
    0x2c5a9b0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a9b5: add    rbx,0x4
    0x2c5a9b9: cmp    r12,rbx
    0x2c5a9bc: jne    2c5a980
    0x2c5a9be: add    rsp,0x8
    0x2c5a9c2: pop    rbx
    0x2c5a9c3: pop    r12
    0x2c5a9c5: pop    r13
    0x2c5a9c7: pop    r14
    0x2c5a9c9: pop    r15
    0x2c5a9cb: pop    rbp
    0x2c5a9cc: ret
    0x2c5a9cd: mov    rbx,rax
    0x2c5a9d0: mov    rdi,rsp
    0x2c5a9d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5a9d8: mov    rdi,rbx
    0x2c5a9db: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5a920";
}
// XP2 pending 0x2c5ab90
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5ab90: push   r15
    0x2c5ab92: push   r14
    0x2c5ab94: push   r13
    0x2c5ab96: push   r12
    0x2c5ab98: push   rbx
    0x2c5ab99: mov    r14,rsi
    0x2c5ab9c: mov    r12,rdi
    0x2c5ab9f: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5aba4: mov    r15,rax
    0x2c5aba7: add    r12,0xc
    0x2c5abab: mov    rdi,r12
    0x2c5abae: call   1edb120 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::size() const@plt>
    0x2c5abb3: test   eax,eax
    0x2c5abb5: je     2c5ac36
    0x2c5abb7: xor    ebx,ebx
    0x2c5abb9: nop    DWORD PTR [rax+0x0]
    0x2c5abc0: mov    rdi,r12
    0x2c5abc3: mov    rsi,rbx
    0x2c5abc6: call   1f5eef0 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5abcb: cmp    DWORD PTR [rax],0xffffffff
    0x2c5abce: je     2c5ac10
    0x2c5abd0: mov    rdi,r12
    0x2c5abd3: mov    rsi,rbx
    0x2c5abd6: call   1f5eef0 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5abdb: mov    esi,DWORD PTR [rax]
    0x2c5abdd: mov    rdi,r15
    0x2c5abe0: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2c5abe5: test   rax,rax
    0x2c5abe8: je     2c5ac10
    0x2c5abea: mov    rdi,rax
    0x2c5abed: call   1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2c5abf2: mov    r13,rax
    0x2c5abf5: mov    rdi,r14
    0x2c5abf8: mov    rsi,rbx
    0x2c5abfb: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ac00: mov    rdi,rax
    0x2c5ac03: mov    rsi,r13
    0x2c5ac06: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5ac0b: jmp    2c5ac23
    0x2c5ac0d: nop    DWORD PTR [rax]
    0x2c5ac10: mov    rdi,r14
    0x2c5ac13: mov    rsi,rbx
    0x2c5ac16: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5ac1b: mov    rdi,rax
    0x2c5ac1e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ac23: add    rbx,0x1
    0x2c5ac27: mov    rdi,r12
    0x2c5ac2a: call   1edb120 <Types::StaticArray<GameCore::PolicyTypes, 64ul>::size() const@plt>
    0x2c5ac2f: mov    eax,eax
    0x2c5ac31: cmp    rbx,rax
    0x2c5ac34: jb     2c5abc0
    0x2c5ac36: pop    rbx
    0x2c5ac37: pop    r12
    0x2c5ac39: pop    r13
    0x2c5ac3b: pop    r14
    0x2c5ac3d: pop    r15
    0x2c5ac3f: ret
    */
    throw "TODO: reconstruct 0x2c5ab90";
}
// XP2 pending 0x2c5acb0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5acb0: push   rbp
    0x2c5acb1: push   r14
    0x2c5acb3: push   rbx
    0x2c5acb4: sub    rsp,0x10
    0x2c5acb8: mov    rbx,rsi
    0x2c5acbb: mov    r14,rdi
    0x2c5acbe: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5acc6: lea    rsi,[rsp+0xc]
    0x2c5accb: mov    rdi,rbx
    0x2c5acce: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5acd3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5acd7: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5acdc: mov    rdi,rbx
    0x2c5acdf: mov    esi,ebp
    0x2c5ace1: mov    rdx,rax
    0x2c5ace4: call   1e4f110 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x2c5ace9: lea    rsi,[r14+0x110]
    0x2c5acf0: mov    rdi,rbx
    0x2c5acf3: call   1f26d70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5acf8: lea    rsi,[r14+0xc]
    0x2c5acfc: mov    rdi,rbx
    0x2c5acff: call   1f344a0 <Serialization::OStream& Serialization::operator<< <GameCore::PolicyTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul> const&)@plt>
    0x2c5ad04: mov    rax,rbx
    0x2c5ad07: add    rsp,0x10
    0x2c5ad0b: pop    rbx
    0x2c5ad0c: pop    r14
    0x2c5ad0e: pop    rbp
    0x2c5ad0f: ret
    */
    throw "TODO: reconstruct 0x2c5acb0";
}
// XP2 pending 0x2c5ad10
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5ad10: push   r14
    0x2c5ad12: push   rbx
    0x2c5ad13: sub    rsp,0x18
    0x2c5ad17: mov    r14,rsi
    0x2c5ad1a: mov    rbx,rdi
    0x2c5ad1d: lea    rsi,[rsp+0xc]
    0x2c5ad22: mov    rdi,r14
    0x2c5ad25: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5ad2a: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2c5ad2f: mov    rdi,r14
    0x2c5ad32: mov    rsi,rax
    0x2c5ad35: call   1f42c00 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy> const&)@plt>
    0x2c5ad3a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ad3d: lea    rsi,[rbx+0x110]
    0x2c5ad44: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ad48: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5ad50: lea    rcx,[rsp+0x14]
    0x2c5ad55: mov    rdi,r14
    0x2c5ad58: mov    r8,rsi
    0x2c5ad5b: call   1e32650 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ad60: add    rbx,0xc
    0x2c5ad64: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ad68: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5ad70: lea    rcx,[rsp+0x10]
    0x2c5ad75: mov    rdi,r14
    0x2c5ad78: mov    rsi,rbx
    0x2c5ad7b: mov    r8,rbx
    0x2c5ad7e: call   1f6a9c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::PolicyTypes, 64ul>, Types::StaticArray<GameCore::PolicyTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::PolicyTypes, 64ul>&)@plt>
    0x2c5ad83: mov    rax,r14
    0x2c5ad86: add    rsp,0x18
    0x2c5ad8a: pop    rbx
    0x2c5ad8b: pop    r14
    0x2c5ad8d: ret
    */
    throw "TODO: reconstruct 0x2c5ad10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionProjectTarget
// XP2 pending 0x2c5f440
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f440: push   rbx
    0x2c5f441: mov    rbx,rdi
    0x2c5f444: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f449: mov    rax,QWORD PTR [rip+0xeba5d0]        # 3b19a20 <vtable for GameCore::Congress::ResolutionProjectTarget+0x31238>
    0x2c5f450: add    rax,0x10
    0x2c5f454: mov    QWORD PTR [rbx],rax
    0x2c5f457: add    rbx,0x110
    0x2c5f45e: mov    rdi,rbx
    0x2c5f461: pop    rbx
    0x2c5f462: jmp    1efaad0 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f440";
}
// XP2 pending 0x2c63320
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63320: mov    rax,QWORD PTR [rip+0xeb66f9]        # 3b19a20 <vtable for GameCore::Congress::ResolutionProjectTarget+0x31238>
    0x2c63327: add    rax,0x10
    0x2c6332b: mov    QWORD PTR [rdi],rax
    0x2c6332e: add    rdi,0x110
    0x2c63335: jmp    1e6a6e0 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63320";
}
// XP2 pending 0x2c5b4e0
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5b4e0: push   r14
    0x2c5b4e2: push   rbx
    0x2c5b4e3: push   rax
    0x2c5b4e4: mov    rbx,rsi
    0x2c5b4e7: mov    r14,rdi
    0x2c5b4ea: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b4ef: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5b4f2: mov    rdi,rax
    0x2c5b4f5: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x2c5b4fa: test   rax,rax
    0x2c5b4fd: je     2c5b514
    0x2c5b4ff: mov    rdi,rax
    0x2c5b502: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b507: mov    rdi,r14
    0x2c5b50a: mov    rsi,rax
    0x2c5b50d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b512: jmp    2c5b51c
    0x2c5b514: mov    rdi,r14
    0x2c5b517: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5b51c: mov    rax,r14
    0x2c5b51f: add    rsp,0x8
    0x2c5b523: pop    rbx
    0x2c5b524: pop    r14
    0x2c5b526: ret
    */
    throw "TODO: reconstruct 0x2c5b4e0";
}
// XP2 pending 0x2c5b640
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5b640: push   rbp
    0x2c5b641: push   r15
    0x2c5b643: push   r14
    0x2c5b645: push   r13
    0x2c5b647: push   r12
    0x2c5b649: push   rbx
    0x2c5b64a: push   rax
    0x2c5b64b: mov    r14,rdx
    0x2c5b64e: mov    ebp,esi
    0x2c5b650: mov    rbx,rdi
    0x2c5b653: mov    rdi,r14
    0x2c5b656: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b65b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b660: mov    r15,rax
    0x2c5b663: add    rbx,0x110
    0x2c5b66a: movsxd rsi,ebp
    0x2c5b66d: mov    rdi,rbx
    0x2c5b670: call   1ec8b20 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b675: mov    rbp,rax
    0x2c5b678: mov    rdi,rbp
    0x2c5b67b: call   1e1ce00 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b680: mov    rbx,rax
    0x2c5b683: mov    rdi,rbp
    0x2c5b686: call   1e9bfb0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b68b: mov    r12,rax
    0x2c5b68e: cmp    rbx,r12
    0x2c5b691: je     2c5b6de
    0x2c5b693: mov    r13,rsp
    0x2c5b696: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b6a0: mov    esi,DWORD PTR [rbx]
    0x2c5b6a2: mov    rdi,r15
    0x2c5b6a5: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b6aa: test   rax,rax
    0x2c5b6ad: je     2c5b6d5
    0x2c5b6af: mov    rdi,rax
    0x2c5b6b2: call   1f2e640 <GameCore::Definition::Project::GetProjectType() const@plt>
    0x2c5b6b7: mov    rdi,r13
    0x2c5b6ba: mov    rsi,rax
    0x2c5b6bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b6c2: mov    rdi,r14
    0x2c5b6c5: mov    rsi,r13
    0x2c5b6c8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b6cd: mov    rdi,r13
    0x2c5b6d0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b6d5: add    rbx,0x4
    0x2c5b6d9: cmp    r12,rbx
    0x2c5b6dc: jne    2c5b6a0
    0x2c5b6de: add    rsp,0x8
    0x2c5b6e2: pop    rbx
    0x2c5b6e3: pop    r12
    0x2c5b6e5: pop    r13
    0x2c5b6e7: pop    r14
    0x2c5b6e9: pop    r15
    0x2c5b6eb: pop    rbp
    0x2c5b6ec: ret
    0x2c5b6ed: mov    rbx,rax
    0x2c5b6f0: mov    rdi,rsp
    0x2c5b6f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b6f8: mov    rdi,rbx
    0x2c5b6fb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5b640";
}
// XP2 pending 0x2c5b700
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5b700: push   rbp
    0x2c5b701: push   r15
    0x2c5b703: push   r14
    0x2c5b705: push   r13
    0x2c5b707: push   r12
    0x2c5b709: push   rbx
    0x2c5b70a: push   rax
    0x2c5b70b: mov    r14,rdx
    0x2c5b70e: mov    ebp,esi
    0x2c5b710: mov    rbx,rdi
    0x2c5b713: mov    rdi,r14
    0x2c5b716: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5b71b: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b720: mov    r15,rax
    0x2c5b723: add    rbx,0x110
    0x2c5b72a: movsxd rsi,ebp
    0x2c5b72d: mov    rdi,rbx
    0x2c5b730: call   1ec8b20 <Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b735: mov    rbp,rax
    0x2c5b738: mov    rdi,rbp
    0x2c5b73b: call   1e1ce00 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5b740: mov    rbx,rax
    0x2c5b743: mov    rdi,rbp
    0x2c5b746: call   1e9bfb0 <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5b74b: mov    r12,rax
    0x2c5b74e: cmp    rbx,r12
    0x2c5b751: je     2c5b79e
    0x2c5b753: mov    r13,rsp
    0x2c5b756: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5b760: mov    esi,DWORD PTR [rbx]
    0x2c5b762: mov    rdi,r15
    0x2c5b765: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b76a: test   rax,rax
    0x2c5b76d: je     2c5b795
    0x2c5b76f: mov    rdi,rax
    0x2c5b772: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b777: mov    rdi,r13
    0x2c5b77a: mov    rsi,rax
    0x2c5b77d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5b782: mov    rdi,r14
    0x2c5b785: mov    rsi,r13
    0x2c5b788: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5b78d: mov    rdi,r13
    0x2c5b790: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b795: add    rbx,0x4
    0x2c5b799: cmp    r12,rbx
    0x2c5b79c: jne    2c5b760
    0x2c5b79e: add    rsp,0x8
    0x2c5b7a2: pop    rbx
    0x2c5b7a3: pop    r12
    0x2c5b7a5: pop    r13
    0x2c5b7a7: pop    r14
    0x2c5b7a9: pop    r15
    0x2c5b7ab: pop    rbp
    0x2c5b7ac: ret
    0x2c5b7ad: mov    rbx,rax
    0x2c5b7b0: mov    rdi,rsp
    0x2c5b7b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5b7b8: mov    rdi,rbx
    0x2c5b7bb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5b700";
}
// XP2 pending 0x2c5b970
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5b970: push   r15
    0x2c5b972: push   r14
    0x2c5b974: push   r13
    0x2c5b976: push   r12
    0x2c5b978: push   rbx
    0x2c5b979: mov    r14,rsi
    0x2c5b97c: mov    r12,rdi
    0x2c5b97f: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5b984: mov    r15,rax
    0x2c5b987: add    r12,0xc
    0x2c5b98b: mov    rdi,r12
    0x2c5b98e: call   1fa72d0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::size() const@plt>
    0x2c5b993: test   eax,eax
    0x2c5b995: je     2c5ba16
    0x2c5b997: xor    ebx,ebx
    0x2c5b999: nop    DWORD PTR [rax+0x0]
    0x2c5b9a0: mov    rdi,r12
    0x2c5b9a3: mov    rsi,rbx
    0x2c5b9a6: call   1e004a0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b9ab: cmp    DWORD PTR [rax],0xffffffff
    0x2c5b9ae: je     2c5b9f0
    0x2c5b9b0: mov    rdi,r12
    0x2c5b9b3: mov    rsi,rbx
    0x2c5b9b6: call   1e004a0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5b9bb: mov    esi,DWORD PTR [rax]
    0x2c5b9bd: mov    rdi,r15
    0x2c5b9c0: call   1e35240 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::At(unsigned int) const@plt>
    0x2c5b9c5: test   rax,rax
    0x2c5b9c8: je     2c5b9f0
    0x2c5b9ca: mov    rdi,rax
    0x2c5b9cd: call   1f7f6a0 <GameCore::Definition::Project::GetName() const@plt>
    0x2c5b9d2: mov    r13,rax
    0x2c5b9d5: mov    rdi,r14
    0x2c5b9d8: mov    rsi,rbx
    0x2c5b9db: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b9e0: mov    rdi,rax
    0x2c5b9e3: mov    rsi,r13
    0x2c5b9e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5b9eb: jmp    2c5ba03
    0x2c5b9ed: nop    DWORD PTR [rax]
    0x2c5b9f0: mov    rdi,r14
    0x2c5b9f3: mov    rsi,rbx
    0x2c5b9f6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5b9fb: mov    rdi,rax
    0x2c5b9fe: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5ba03: add    rbx,0x1
    0x2c5ba07: mov    rdi,r12
    0x2c5ba0a: call   1fa72d0 <Types::StaticArray<GameCore::ProjectTypes, 64ul>::size() const@plt>
    0x2c5ba0f: mov    eax,eax
    0x2c5ba11: cmp    rbx,rax
    0x2c5ba14: jb     2c5b9a0
    0x2c5ba16: pop    rbx
    0x2c5ba17: pop    r12
    0x2c5ba19: pop    r13
    0x2c5ba1b: pop    r14
    0x2c5ba1d: pop    r15
    0x2c5ba1f: ret
    */
    throw "TODO: reconstruct 0x2c5b970";
}
// XP2 pending 0x2c5ba90
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5ba90: push   rbp
    0x2c5ba91: push   r14
    0x2c5ba93: push   rbx
    0x2c5ba94: sub    rsp,0x10
    0x2c5ba98: mov    rbx,rsi
    0x2c5ba9b: mov    r14,rdi
    0x2c5ba9e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5baa6: lea    rsi,[rsp+0xc]
    0x2c5baab: mov    rdi,rbx
    0x2c5baae: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5bab3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5bab7: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5babc: mov    rdi,rbx
    0x2c5babf: mov    esi,ebp
    0x2c5bac1: mov    rdx,rax
    0x2c5bac4: call   1e3ec00 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x2c5bac9: lea    rsi,[r14+0x110]
    0x2c5bad0: mov    rdi,rbx
    0x2c5bad3: call   1e2bfc0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5bad8: lea    rsi,[r14+0xc]
    0x2c5badc: mov    rdi,rbx
    0x2c5badf: call   1f37b50 <Serialization::OStream& Serialization::operator<< <GameCore::ProjectTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul> const&)@plt>
    0x2c5bae4: mov    rax,rbx
    0x2c5bae7: add    rsp,0x10
    0x2c5baeb: pop    rbx
    0x2c5baec: pop    r14
    0x2c5baee: pop    rbp
    0x2c5baef: ret
    */
    throw "TODO: reconstruct 0x2c5ba90";
}
// XP2 pending 0x2c5baf0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5baf0: push   r14
    0x2c5baf2: push   rbx
    0x2c5baf3: sub    rsp,0x18
    0x2c5baf7: mov    r14,rsi
    0x2c5bafa: mov    rbx,rdi
    0x2c5bafd: lea    rsi,[rsp+0xc]
    0x2c5bb02: mov    rdi,r14
    0x2c5bb05: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5bb0a: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x2c5bb0f: mov    rdi,r14
    0x2c5bb12: mov    rsi,rax
    0x2c5bb15: call   1e028b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project> const&)@plt>
    0x2c5bb1a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5bb1d: lea    rsi,[rbx+0x110]
    0x2c5bb24: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5bb28: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5bb30: lea    rcx,[rsp+0x14]
    0x2c5bb35: mov    rdi,r14
    0x2c5bb38: mov    r8,rsi
    0x2c5bb3b: call   1f4e6e0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5bb40: add    rbx,0xc
    0x2c5bb44: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5bb48: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5bb50: lea    rcx,[rsp+0x10]
    0x2c5bb55: mov    rdi,r14
    0x2c5bb58: mov    rsi,rbx
    0x2c5bb5b: mov    r8,rbx
    0x2c5bb5e: call   1e82cf0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ProjectTypes, 64ul>, Types::StaticArray<GameCore::ProjectTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ProjectTypes, 64ul>&)@plt>
    0x2c5bb63: mov    rax,r14
    0x2c5bb66: add    rsp,0x18
    0x2c5bb6a: pop    rbx
    0x2c5bb6b: pop    r14
    0x2c5bb6d: ret
    */
    throw "TODO: reconstruct 0x2c5baf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionReligionTarget
// XP2 pending 0x2c5f320
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f320: push   rbx
    0x2c5f321: mov    rbx,rdi
    0x2c5f324: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f329: mov    rax,QWORD PTR [rip+0xea9560]        # 3b08890 <vtable for GameCore::Congress::ResolutionReligionTarget+0x20a68>
    0x2c5f330: add    rax,0x10
    0x2c5f334: mov    QWORD PTR [rbx],rax
    0x2c5f337: add    rbx,0x110
    0x2c5f33e: mov    rdi,rbx
    0x2c5f341: pop    rbx
    0x2c5f342: jmp    1ead770 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f320";
}
// XP2 pending 0x2c62ba0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c62ba0: mov    rax,QWORD PTR [rip+0xea5ce9]        # 3b08890 <vtable for GameCore::Congress::ResolutionReligionTarget+0x20a68>
    0x2c62ba7: add    rax,0x10
    0x2c62bab: mov    QWORD PTR [rdi],rax
    0x2c62bae: add    rdi,0x110
    0x2c62bb5: jmp    1f0be50 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c62ba0";
}
// XP2 pending 0x2c58b80
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c58b80: push   r14
    0x2c58b82: push   rbx
    0x2c58b83: push   rax
    0x2c58b84: mov    rbx,rsi
    0x2c58b87: mov    r14,rdi
    0x2c58b8a: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58b8f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c58b92: mov    rdi,rax
    0x2c58b95: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58b9a: mov    rdi,r14
    0x2c58b9d: test   rax,rax
    0x2c58ba0: je     2c58bac
    0x2c58ba2: mov    rsi,rax
    0x2c58ba5: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58baa: jmp    2c58bb1
    0x2c58bac: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c58bb1: mov    rax,r14
    0x2c58bb4: add    rsp,0x8
    0x2c58bb8: pop    rbx
    0x2c58bb9: pop    r14
    0x2c58bbb: ret
    */
    throw "TODO: reconstruct 0x2c58b80";
}
// XP2 pending 0x2c58ca0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c58ca0: push   rbp
    0x2c58ca1: push   r15
    0x2c58ca3: push   r14
    0x2c58ca5: push   r13
    0x2c58ca7: push   r12
    0x2c58ca9: push   rbx
    0x2c58caa: push   rax
    0x2c58cab: mov    r14,rdx
    0x2c58cae: mov    ebp,esi
    0x2c58cb0: mov    rbx,rdi
    0x2c58cb3: mov    rdi,r14
    0x2c58cb6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c58cbb: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58cc0: mov    r15,rax
    0x2c58cc3: add    rbx,0x110
    0x2c58cca: movsxd rsi,ebp
    0x2c58ccd: mov    rdi,rbx
    0x2c58cd0: call   1ee6db0 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c58cd5: mov    rbp,rax
    0x2c58cd8: mov    rdi,rbp
    0x2c58cdb: call   1f66bc0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58ce0: mov    rbx,rax
    0x2c58ce3: mov    rdi,rbp
    0x2c58ce6: call   1ed5bd0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58ceb: mov    r12,rax
    0x2c58cee: cmp    rbx,r12
    0x2c58cf1: je     2c58d36
    0x2c58cf3: mov    r13,rsp
    0x2c58cf6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58d00: mov    esi,DWORD PTR [rbx]
    0x2c58d02: mov    rdi,r15
    0x2c58d05: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58d0a: test   rax,rax
    0x2c58d0d: je     2c58d2d
    0x2c58d0f: mov    rdi,r13
    0x2c58d12: mov    rsi,rax
    0x2c58d15: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58d1a: mov    rdi,r14
    0x2c58d1d: mov    rsi,r13
    0x2c58d20: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c58d25: mov    rdi,r13
    0x2c58d28: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58d2d: add    rbx,0x4
    0x2c58d31: cmp    r12,rbx
    0x2c58d34: jne    2c58d00
    0x2c58d36: add    rsp,0x8
    0x2c58d3a: pop    rbx
    0x2c58d3b: pop    r12
    0x2c58d3d: pop    r13
    0x2c58d3f: pop    r14
    0x2c58d41: pop    r15
    0x2c58d43: pop    rbp
    0x2c58d44: ret
    0x2c58d45: mov    rbx,rax
    0x2c58d48: mov    rdi,rsp
    0x2c58d4b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58d50: mov    rdi,rbx
    0x2c58d53: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c58ca0";
}
// XP2 pending 0x2c58d60
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c58d60: push   rbp
    0x2c58d61: push   r15
    0x2c58d63: push   r14
    0x2c58d65: push   r13
    0x2c58d67: push   r12
    0x2c58d69: push   rbx
    0x2c58d6a: push   rax
    0x2c58d6b: mov    r14,rdx
    0x2c58d6e: mov    ebp,esi
    0x2c58d70: mov    rbx,rdi
    0x2c58d73: mov    rdi,r14
    0x2c58d76: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c58d7b: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58d80: mov    r15,rax
    0x2c58d83: add    rbx,0x110
    0x2c58d8a: movsxd rsi,ebp
    0x2c58d8d: mov    rdi,rbx
    0x2c58d90: call   1ee6db0 <Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c58d95: mov    rbp,rax
    0x2c58d98: mov    rdi,rbp
    0x2c58d9b: call   1f66bc0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c58da0: mov    rbx,rax
    0x2c58da3: mov    rdi,rbp
    0x2c58da6: call   1ed5bd0 <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c58dab: mov    r12,rax
    0x2c58dae: cmp    rbx,r12
    0x2c58db1: je     2c58df6
    0x2c58db3: mov    r13,rsp
    0x2c58db6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c58dc0: mov    esi,DWORD PTR [rbx]
    0x2c58dc2: mov    rdi,r15
    0x2c58dc5: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c58dca: test   rax,rax
    0x2c58dcd: je     2c58ded
    0x2c58dcf: mov    rdi,r13
    0x2c58dd2: mov    rsi,rax
    0x2c58dd5: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c58dda: mov    rdi,r14
    0x2c58ddd: mov    rsi,r13
    0x2c58de0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c58de5: mov    rdi,r13
    0x2c58de8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58ded: add    rbx,0x4
    0x2c58df1: cmp    r12,rbx
    0x2c58df4: jne    2c58dc0
    0x2c58df6: add    rsp,0x8
    0x2c58dfa: pop    rbx
    0x2c58dfb: pop    r12
    0x2c58dfd: pop    r13
    0x2c58dff: pop    r14
    0x2c58e01: pop    r15
    0x2c58e03: pop    rbp
    0x2c58e04: ret
    0x2c58e05: mov    rbx,rax
    0x2c58e08: mov    rdi,rsp
    0x2c58e0b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c58e10: mov    rdi,rbx
    0x2c58e13: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c58d60";
}
// XP2 pending 0x2c58fd0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c58fd0: push   rbp
    0x2c58fd1: push   r15
    0x2c58fd3: push   r14
    0x2c58fd5: push   r13
    0x2c58fd7: push   r12
    0x2c58fd9: push   rbx
    0x2c58fda: push   rax
    0x2c58fdb: mov    r14,rsi
    0x2c58fde: mov    r12,rdi
    0x2c58fe1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2c58fe6: mov    r15,rax
    0x2c58fe9: add    r12,0xc
    0x2c58fed: mov    rdi,r12
    0x2c58ff0: call   1f97750 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::size() const@plt>
    0x2c58ff5: test   eax,eax
    0x2c58ff7: je     2c5909a
    0x2c58ffd: xor    ebx,ebx
    0x2c58fff: mov    r13,rsp
    0x2c59002: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59010: mov    rdi,r12
    0x2c59013: mov    rsi,rbx
    0x2c59016: call   1e5c550 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5901b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5901e: je     2c59070
    0x2c59020: mov    rdi,r12
    0x2c59023: mov    rsi,rbx
    0x2c59026: call   1e5c550 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5902b: mov    esi,DWORD PTR [rax]
    0x2c5902d: mov    rdi,r15
    0x2c59030: call   1ecdcb0 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes) const@plt>
    0x2c59035: test   rax,rax
    0x2c59038: je     2c59070
    0x2c5903a: mov    rdi,r13
    0x2c5903d: mov    rsi,rax
    0x2c59040: call   1f4d730 <GameCore::Game::ReligionData::GetName() const@plt>
    0x2c59045: mov    rdi,r13
    0x2c59048: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2c5904d: mov    rbp,rax
    0x2c59050: mov    rdi,r14
    0x2c59053: mov    rsi,rbx
    0x2c59056: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5905b: mov    rdi,rax
    0x2c5905e: mov    rsi,rbp
    0x2c59061: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c59066: mov    rdi,r13
    0x2c59069: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5906e: jmp    2c59083
    0x2c59070: mov    rdi,r14
    0x2c59073: mov    rsi,rbx
    0x2c59076: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5907b: mov    rdi,rax
    0x2c5907e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59083: add    rbx,0x1
    0x2c59087: mov    rdi,r12
    0x2c5908a: call   1f97750 <Types::StaticArray<GameCore::ReligionTypes, 64ul>::size() const@plt>
    0x2c5908f: mov    eax,eax
    0x2c59091: cmp    rbx,rax
    0x2c59094: jb     2c59010
    0x2c5909a: add    rsp,0x8
    0x2c5909e: pop    rbx
    0x2c5909f: pop    r12
    0x2c590a1: pop    r13
    0x2c590a3: pop    r14
    0x2c590a5: pop    r15
    0x2c590a7: pop    rbp
    0x2c590a8: ret
    0x2c590a9: mov    rbx,rax
    0x2c590ac: mov    rdi,rsp
    0x2c590af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c590b4: mov    rdi,rbx
    0x2c590b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c58fd0";
}
// XP2 pending 0x2c59130
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59130: push   r14
    0x2c59132: push   rbx
    0x2c59133: push   rax
    0x2c59134: mov    rbx,rsi
    0x2c59137: mov    r14,rdi
    0x2c5913a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c59142: lea    rsi,[rsp+0x4]
    0x2c59147: mov    rdi,rbx
    0x2c5914a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5914f: lea    rsi,[r14+0x8]
    0x2c59153: mov    rdi,rbx
    0x2c59156: call   1eabb60 <Serialization::operator<<(Serialization::OStream&, GameCore::ReligionTypes const&)@plt>
    0x2c5915b: lea    rsi,[r14+0x110]
    0x2c59162: mov    rdi,rbx
    0x2c59165: call   1e04430 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5916a: lea    rsi,[r14+0xc]
    0x2c5916e: mov    rdi,rbx
    0x2c59171: call   1f0baf0 <Serialization::OStream& Serialization::operator<< <GameCore::ReligionTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul> const&)@plt>
    0x2c59176: mov    rax,rbx
    0x2c59179: add    rsp,0x8
    0x2c5917d: pop    rbx
    0x2c5917e: pop    r14
    0x2c59180: ret
    */
    throw "TODO: reconstruct 0x2c59130";
}
// XP2 pending 0x2c59190
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59190: push   r14
    0x2c59192: push   rbx
    0x2c59193: push   rax
    0x2c59194: mov    r14,rsi
    0x2c59197: mov    rbx,rdi
    0x2c5919a: lea    rsi,[rsp+0x4]
    0x2c5919f: mov    rdi,r14
    0x2c591a2: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c591a7: lea    rsi,[rbx+0x8]
    0x2c591ab: mov    rdi,r14
    0x2c591ae: call   1eabd10 <Serialization::operator>>(Serialization::IStream&, GameCore::ReligionTypes&)@plt>
    0x2c591b3: lea    rsi,[rbx+0x110]
    0x2c591ba: mov    rdi,r14
    0x2c591bd: call   1f1c6f0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ReligionTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c591c2: add    rbx,0xc
    0x2c591c6: mov    edx,DWORD PTR [rsp+0x4]
    0x2c591ca: mov    DWORD PTR [rsp],0x2
    0x2c591d1: mov    rcx,rsp
    0x2c591d4: mov    rdi,r14
    0x2c591d7: mov    rsi,rbx
    0x2c591da: mov    r8,rbx
    0x2c591dd: call   1e25310 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ReligionTypes, 64ul>, Types::StaticArray<GameCore::ReligionTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ReligionTypes, 64ul>&)@plt>
    0x2c591e2: mov    rax,r14
    0x2c591e5: add    rsp,0x8
    0x2c591e9: pop    rbx
    0x2c591ea: pop    r14
    0x2c591ec: ret
    */
    throw "TODO: reconstruct 0x2c59190";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionResourceTarget
// XP2 pending 0x2c5f350
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f350: push   rbx
    0x2c5f351: mov    rbx,rdi
    0x2c5f354: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f359: mov    rax,QWORD PTR [rip+0xeaec40]        # 3b0dfa0 <vtable for GameCore::Congress::ResolutionResourceTarget+0x25fd8>
    0x2c5f360: add    rax,0x10
    0x2c5f364: mov    QWORD PTR [rbx],rax
    0x2c5f367: add    rbx,0x110
    0x2c5f36e: mov    rdi,rbx
    0x2c5f371: pop    rbx
    0x2c5f372: jmp    1ef5670 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f350";
}
// XP2 pending 0x2c62ce0
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c62ce0: mov    rax,QWORD PTR [rip+0xeab2b9]        # 3b0dfa0 <vtable for GameCore::Congress::ResolutionResourceTarget+0x25fd8>
    0x2c62ce7: add    rax,0x10
    0x2c62ceb: mov    QWORD PTR [rdi],rax
    0x2c62cee: add    rdi,0x110
    0x2c62cf5: jmp    1e64680 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c62ce0";
}
// XP2 pending 0x2c59250
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c59250: push   r14
    0x2c59252: push   rbx
    0x2c59253: push   rax
    0x2c59254: mov    rbx,rsi
    0x2c59257: mov    r14,rdi
    0x2c5925a: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c5925f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c59262: mov    rdi,rax
    0x2c59265: call   1f88380 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::Find(unsigned int) const@plt>
    0x2c5926a: test   rax,rax
    0x2c5926d: je     2c59284
    0x2c5926f: mov    rdi,rax
    0x2c59272: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59277: mov    rdi,r14
    0x2c5927a: mov    rsi,rax
    0x2c5927d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59282: jmp    2c5928c
    0x2c59284: mov    rdi,r14
    0x2c59287: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5928c: mov    rax,r14
    0x2c5928f: add    rsp,0x8
    0x2c59293: pop    rbx
    0x2c59294: pop    r14
    0x2c59296: ret
    */
    throw "TODO: reconstruct 0x2c59250";
}
// XP2 pending 0x2c593b0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c593b0: push   rbp
    0x2c593b1: push   r15
    0x2c593b3: push   r14
    0x2c593b5: push   r13
    0x2c593b7: push   r12
    0x2c593b9: push   rbx
    0x2c593ba: push   rax
    0x2c593bb: mov    r14,rdx
    0x2c593be: mov    ebp,esi
    0x2c593c0: mov    rbx,rdi
    0x2c593c3: mov    rdi,r14
    0x2c593c6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c593cb: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c593d0: mov    r15,rax
    0x2c593d3: add    rbx,0x110
    0x2c593da: movsxd rsi,ebp
    0x2c593dd: mov    rdi,rbx
    0x2c593e0: call   1f13a10 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c593e5: mov    rbp,rax
    0x2c593e8: mov    rdi,rbp
    0x2c593eb: call   1eb7d80 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c593f0: mov    rbx,rax
    0x2c593f3: mov    rdi,rbp
    0x2c593f6: call   1f174f0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c593fb: mov    r12,rax
    0x2c593fe: cmp    rbx,r12
    0x2c59401: je     2c5944e
    0x2c59403: mov    r13,rsp
    0x2c59406: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59410: mov    esi,DWORD PTR [rbx]
    0x2c59412: mov    rdi,r15
    0x2c59415: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c5941a: test   rax,rax
    0x2c5941d: je     2c59445
    0x2c5941f: mov    rdi,rax
    0x2c59422: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59427: mov    rdi,r13
    0x2c5942a: mov    rsi,rax
    0x2c5942d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59432: mov    rdi,r14
    0x2c59435: mov    rsi,r13
    0x2c59438: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5943d: mov    rdi,r13
    0x2c59440: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59445: add    rbx,0x4
    0x2c59449: cmp    r12,rbx
    0x2c5944c: jne    2c59410
    0x2c5944e: add    rsp,0x8
    0x2c59452: pop    rbx
    0x2c59453: pop    r12
    0x2c59455: pop    r13
    0x2c59457: pop    r14
    0x2c59459: pop    r15
    0x2c5945b: pop    rbp
    0x2c5945c: ret
    0x2c5945d: mov    rbx,rax
    0x2c59460: mov    rdi,rsp
    0x2c59463: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59468: mov    rdi,rbx
    0x2c5946b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c593b0";
}
// XP2 pending 0x2c59470
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c59470: push   rbp
    0x2c59471: push   r15
    0x2c59473: push   r14
    0x2c59475: push   r13
    0x2c59477: push   r12
    0x2c59479: push   rbx
    0x2c5947a: push   rax
    0x2c5947b: mov    r14,rdx
    0x2c5947e: mov    ebp,esi
    0x2c59480: mov    rbx,rdi
    0x2c59483: mov    rdi,r14
    0x2c59486: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5948b: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c59490: mov    r15,rax
    0x2c59493: add    rbx,0x110
    0x2c5949a: movsxd rsi,ebp
    0x2c5949d: mov    rdi,rbx
    0x2c594a0: call   1f13a10 <Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c594a5: mov    rbp,rax
    0x2c594a8: mov    rdi,rbp
    0x2c594ab: call   1eb7d80 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c594b0: mov    rbx,rax
    0x2c594b3: mov    rdi,rbp
    0x2c594b6: call   1f174f0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c594bb: mov    r12,rax
    0x2c594be: cmp    rbx,r12
    0x2c594c1: je     2c5950e
    0x2c594c3: mov    r13,rsp
    0x2c594c6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c594d0: mov    esi,DWORD PTR [rbx]
    0x2c594d2: mov    rdi,r15
    0x2c594d5: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c594da: test   rax,rax
    0x2c594dd: je     2c59505
    0x2c594df: mov    rdi,rax
    0x2c594e2: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c594e7: mov    rdi,r13
    0x2c594ea: mov    rsi,rax
    0x2c594ed: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c594f2: mov    rdi,r14
    0x2c594f5: mov    rsi,r13
    0x2c594f8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c594fd: mov    rdi,r13
    0x2c59500: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59505: add    rbx,0x4
    0x2c59509: cmp    r12,rbx
    0x2c5950c: jne    2c594d0
    0x2c5950e: add    rsp,0x8
    0x2c59512: pop    rbx
    0x2c59513: pop    r12
    0x2c59515: pop    r13
    0x2c59517: pop    r14
    0x2c59519: pop    r15
    0x2c5951b: pop    rbp
    0x2c5951c: ret
    0x2c5951d: mov    rbx,rax
    0x2c59520: mov    rdi,rsp
    0x2c59523: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59528: mov    rdi,rbx
    0x2c5952b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c59470";
}
// XP2 pending 0x2c596e0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c596e0: push   r15
    0x2c596e2: push   r14
    0x2c596e4: push   r13
    0x2c596e6: push   r12
    0x2c596e8: push   rbx
    0x2c596e9: mov    r14,rsi
    0x2c596ec: mov    r12,rdi
    0x2c596ef: call   1e4bf70 <GameCore::Definitions::GetResourceDefinitions()@plt>
    0x2c596f4: mov    r15,rax
    0x2c596f7: add    r12,0xc
    0x2c596fb: mov    rdi,r12
    0x2c596fe: call   1ea44a0 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::size() const@plt>
    0x2c59703: test   eax,eax
    0x2c59705: je     2c59786
    0x2c59707: xor    ebx,ebx
    0x2c59709: nop    DWORD PTR [rax+0x0]
    0x2c59710: mov    rdi,r12
    0x2c59713: mov    rsi,rbx
    0x2c59716: call   1fb5790 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5971b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5971e: je     2c59760
    0x2c59720: mov    rdi,r12
    0x2c59723: mov    rsi,rbx
    0x2c59726: call   1fb5790 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5972b: mov    esi,DWORD PTR [rax]
    0x2c5972d: mov    rdi,r15
    0x2c59730: call   1e52a10 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>::At(unsigned int) const@plt>
    0x2c59735: test   rax,rax
    0x2c59738: je     2c59760
    0x2c5973a: mov    rdi,rax
    0x2c5973d: call   1ec56e0 <GameCore::Definition::Resource::GetName() const@plt>
    0x2c59742: mov    r13,rax
    0x2c59745: mov    rdi,r14
    0x2c59748: mov    rsi,rbx
    0x2c5974b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59750: mov    rdi,rax
    0x2c59753: mov    rsi,r13
    0x2c59756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5975b: jmp    2c59773
    0x2c5975d: nop    DWORD PTR [rax]
    0x2c59760: mov    rdi,r14
    0x2c59763: mov    rsi,rbx
    0x2c59766: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5976b: mov    rdi,rax
    0x2c5976e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59773: add    rbx,0x1
    0x2c59777: mov    rdi,r12
    0x2c5977a: call   1ea44a0 <Types::StaticArray<GameCore::ResourceTypes, 64ul>::size() const@plt>
    0x2c5977f: mov    eax,eax
    0x2c59781: cmp    rbx,rax
    0x2c59784: jb     2c59710
    0x2c59786: pop    rbx
    0x2c59787: pop    r12
    0x2c59789: pop    r13
    0x2c5978b: pop    r14
    0x2c5978d: pop    r15
    0x2c5978f: ret
    */
    throw "TODO: reconstruct 0x2c596e0";
}
// XP2 pending 0x2c59800
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59800: push   r14
    0x2c59802: push   rbx
    0x2c59803: push   rax
    0x2c59804: mov    rbx,rsi
    0x2c59807: mov    r14,rdi
    0x2c5980a: mov    DWORD PTR [rsp+0x4],0x2
    0x2c59812: lea    rsi,[rsp+0x4]
    0x2c59817: mov    rdi,rbx
    0x2c5981a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5981f: lea    rsi,[r14+0x8]
    0x2c59823: mov    rdi,rbx
    0x2c59826: call   1fa0880 <Serialization::operator<<(Serialization::OStream&, GameCore::ResourceTypes const&)@plt>
    0x2c5982b: lea    rsi,[r14+0x110]
    0x2c59832: mov    rdi,rbx
    0x2c59835: call   1f43ba0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5983a: lea    rsi,[r14+0xc]
    0x2c5983e: mov    rdi,rbx
    0x2c59841: call   1ed87d0 <Serialization::OStream& Serialization::operator<< <GameCore::ResourceTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul> const&)@plt>
    0x2c59846: mov    rax,rbx
    0x2c59849: add    rsp,0x8
    0x2c5984d: pop    rbx
    0x2c5984e: pop    r14
    0x2c59850: ret
    */
    throw "TODO: reconstruct 0x2c59800";
}
// XP2 pending 0x2c59860
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59860: push   r14
    0x2c59862: push   rbx
    0x2c59863: push   rax
    0x2c59864: mov    r14,rsi
    0x2c59867: mov    rbx,rdi
    0x2c5986a: lea    rsi,[rsp+0x4]
    0x2c5986f: mov    rdi,r14
    0x2c59872: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c59877: lea    rsi,[rbx+0x8]
    0x2c5987b: mov    rdi,r14
    0x2c5987e: call   1f57f90 <Serialization::operator>>(Serialization::IStream&, GameCore::ResourceTypes&)@plt>
    0x2c59883: lea    rsi,[rbx+0x110]
    0x2c5988a: mov    rdi,r14
    0x2c5988d: call   1e43f40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c59892: add    rbx,0xc
    0x2c59896: mov    edx,DWORD PTR [rsp+0x4]
    0x2c5989a: mov    DWORD PTR [rsp],0x2
    0x2c598a1: mov    rcx,rsp
    0x2c598a4: mov    rdi,r14
    0x2c598a7: mov    rsi,rbx
    0x2c598aa: mov    r8,rbx
    0x2c598ad: call   1f09040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::ResourceTypes, 64ul>, Types::StaticArray<GameCore::ResourceTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::ResourceTypes, 64ul>&)@plt>
    0x2c598b2: mov    rax,r14
    0x2c598b5: add    rsp,0x8
    0x2c598b9: pop    rbx
    0x2c598ba: pop    r14
    0x2c598bc: ret
    */
    throw "TODO: reconstruct 0x2c59860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionTarget
// XP2 pending 0x2c61860
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c61860: mov    rax,QWORD PTR [rip+0xeb6f49]        # 3b187b0 <vtable for GameCore::Congress::ResolutionTarget+0x2f118>
    0x2c61867: add    rax,0x10
    0x2c6186b: mov    QWORD PTR [rdi],rax
    0x2c6186e: ret
    */
    throw "TODO: reconstruct 0x2c61860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitOperationTarget
// XP2 pending 0x2c5f5c0
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f5c0: push   rbx
    0x2c5f5c1: mov    rbx,rdi
    0x2c5f5c4: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f5c9: mov    rax,QWORD PTR [rip+0xeb19c0]        # 3b10f90 <vtable for GameCore::Congress::ResolutionUnitOperationTarget+0x27aa8>
    0x2c5f5d0: add    rax,0x10
    0x2c5f5d4: mov    QWORD PTR [rbx],rax
    0x2c5f5d7: add    rbx,0x110
    0x2c5f5de: mov    rdi,rbx
    0x2c5f5e1: pop    rbx
    0x2c5f5e2: jmp    1e8ee50 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f5c0";
}
// XP2 pending 0x2c63d20
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63d20: mov    rax,QWORD PTR [rip+0xead269]        # 3b10f90 <vtable for GameCore::Congress::ResolutionUnitOperationTarget+0x27aa8>
    0x2c63d27: add    rax,0x10
    0x2c63d2b: mov    QWORD PTR [rdi],rax
    0x2c63d2e: add    rdi,0x110
    0x2c63d35: jmp    1e5ba30 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63d20";
}
// XP2 pending 0x2c5ec60
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5ec60: push   r14
    0x2c5ec62: push   rbx
    0x2c5ec63: push   rax
    0x2c5ec64: mov    rbx,rsi
    0x2c5ec67: mov    r14,rdi
    0x2c5ec6a: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5ec6f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5ec72: mov    rdi,rax
    0x2c5ec75: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2c5ec7a: test   rax,rax
    0x2c5ec7d: je     2c5ec94
    0x2c5ec7f: mov    rdi,rax
    0x2c5ec82: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5ec87: mov    rdi,r14
    0x2c5ec8a: mov    rsi,rax
    0x2c5ec8d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ec92: jmp    2c5ec9c
    0x2c5ec94: mov    rdi,r14
    0x2c5ec97: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5ec9c: mov    rax,r14
    0x2c5ec9f: add    rsp,0x8
    0x2c5eca3: pop    rbx
    0x2c5eca4: pop    r14
    0x2c5eca6: ret
    */
    throw "TODO: reconstruct 0x2c5ec60";
}
// XP2 pending 0x2c5edc0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5edc0: push   rbp
    0x2c5edc1: push   r15
    0x2c5edc3: push   r14
    0x2c5edc5: push   r13
    0x2c5edc7: push   r12
    0x2c5edc9: push   rbx
    0x2c5edca: push   rax
    0x2c5edcb: mov    r14,rdx
    0x2c5edce: mov    ebp,esi
    0x2c5edd0: mov    rbx,rdi
    0x2c5edd3: mov    rdi,r14
    0x2c5edd6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5eddb: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5ede0: mov    r15,rax
    0x2c5ede3: add    rbx,0x110
    0x2c5edea: movsxd rsi,ebp
    0x2c5eded: mov    rdi,rbx
    0x2c5edf0: call   1eb49f0 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5edf5: mov    rbp,rax
    0x2c5edf8: mov    rdi,rbp
    0x2c5edfb: call   1efe060 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5ee00: mov    rbx,rax
    0x2c5ee03: mov    rdi,rbp
    0x2c5ee06: call   1e71660 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5ee0b: mov    r12,rax
    0x2c5ee0e: cmp    rbx,r12
    0x2c5ee11: je     2c5ee5e
    0x2c5ee13: mov    r13,rsp
    0x2c5ee16: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5ee20: mov    esi,DWORD PTR [rbx]
    0x2c5ee22: mov    rdi,r15
    0x2c5ee25: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5ee2a: test   rax,rax
    0x2c5ee2d: je     2c5ee55
    0x2c5ee2f: mov    rdi,rax
    0x2c5ee32: call   1e8c290 <GameCore::Definition::UnitOperation::GetOperationType() const@plt>
    0x2c5ee37: mov    rdi,r13
    0x2c5ee3a: mov    rsi,rax
    0x2c5ee3d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ee42: mov    rdi,r14
    0x2c5ee45: mov    rsi,r13
    0x2c5ee48: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5ee4d: mov    rdi,r13
    0x2c5ee50: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ee55: add    rbx,0x4
    0x2c5ee59: cmp    r12,rbx
    0x2c5ee5c: jne    2c5ee20
    0x2c5ee5e: add    rsp,0x8
    0x2c5ee62: pop    rbx
    0x2c5ee63: pop    r12
    0x2c5ee65: pop    r13
    0x2c5ee67: pop    r14
    0x2c5ee69: pop    r15
    0x2c5ee6b: pop    rbp
    0x2c5ee6c: ret
    0x2c5ee6d: mov    rbx,rax
    0x2c5ee70: mov    rdi,rsp
    0x2c5ee73: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ee78: mov    rdi,rbx
    0x2c5ee7b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5edc0";
}
// XP2 pending 0x2c5ee80
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5ee80: push   rbp
    0x2c5ee81: push   r15
    0x2c5ee83: push   r14
    0x2c5ee85: push   r13
    0x2c5ee87: push   r12
    0x2c5ee89: push   rbx
    0x2c5ee8a: push   rax
    0x2c5ee8b: mov    r14,rdx
    0x2c5ee8e: mov    ebp,esi
    0x2c5ee90: mov    rbx,rdi
    0x2c5ee93: mov    rdi,r14
    0x2c5ee96: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5ee9b: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5eea0: mov    r15,rax
    0x2c5eea3: add    rbx,0x110
    0x2c5eeaa: movsxd rsi,ebp
    0x2c5eead: mov    rdi,rbx
    0x2c5eeb0: call   1eb49f0 <Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5eeb5: mov    rbp,rax
    0x2c5eeb8: mov    rdi,rbp
    0x2c5eebb: call   1efe060 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5eec0: mov    rbx,rax
    0x2c5eec3: mov    rdi,rbp
    0x2c5eec6: call   1e71660 <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5eecb: mov    r12,rax
    0x2c5eece: cmp    rbx,r12
    0x2c5eed1: je     2c5ef1e
    0x2c5eed3: mov    r13,rsp
    0x2c5eed6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5eee0: mov    esi,DWORD PTR [rbx]
    0x2c5eee2: mov    rdi,r15
    0x2c5eee5: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5eeea: test   rax,rax
    0x2c5eeed: je     2c5ef15
    0x2c5eeef: mov    rdi,rax
    0x2c5eef2: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5eef7: mov    rdi,r13
    0x2c5eefa: mov    rsi,rax
    0x2c5eefd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5ef02: mov    rdi,r14
    0x2c5ef05: mov    rsi,r13
    0x2c5ef08: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5ef0d: mov    rdi,r13
    0x2c5ef10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ef15: add    rbx,0x4
    0x2c5ef19: cmp    r12,rbx
    0x2c5ef1c: jne    2c5eee0
    0x2c5ef1e: add    rsp,0x8
    0x2c5ef22: pop    rbx
    0x2c5ef23: pop    r12
    0x2c5ef25: pop    r13
    0x2c5ef27: pop    r14
    0x2c5ef29: pop    r15
    0x2c5ef2b: pop    rbp
    0x2c5ef2c: ret
    0x2c5ef2d: mov    rbx,rax
    0x2c5ef30: mov    rdi,rsp
    0x2c5ef33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5ef38: mov    rdi,rbx
    0x2c5ef3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5ee80";
}
// XP2 pending 0x2c5f0f0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5f0f0: push   r15
    0x2c5f0f2: push   r14
    0x2c5f0f4: push   r13
    0x2c5f0f6: push   r12
    0x2c5f0f8: push   rbx
    0x2c5f0f9: mov    r14,rsi
    0x2c5f0fc: mov    r12,rdi
    0x2c5f0ff: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2c5f104: mov    r15,rax
    0x2c5f107: add    r12,0xc
    0x2c5f10b: mov    rdi,r12
    0x2c5f10e: call   1f2d150 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::size() const@plt>
    0x2c5f113: test   eax,eax
    0x2c5f115: je     2c5f196
    0x2c5f117: xor    ebx,ebx
    0x2c5f119: nop    DWORD PTR [rax+0x0]
    0x2c5f120: mov    rdi,r12
    0x2c5f123: mov    rsi,rbx
    0x2c5f126: call   1f3e770 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5f12b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5f12e: je     2c5f170
    0x2c5f130: mov    rdi,r12
    0x2c5f133: mov    rsi,rbx
    0x2c5f136: call   1f3e770 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5f13b: mov    esi,DWORD PTR [rax]
    0x2c5f13d: mov    rdi,r15
    0x2c5f140: call   1fadec0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::At(unsigned int) const@plt>
    0x2c5f145: test   rax,rax
    0x2c5f148: je     2c5f170
    0x2c5f14a: mov    rdi,rax
    0x2c5f14d: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2c5f152: mov    r13,rax
    0x2c5f155: mov    rdi,r14
    0x2c5f158: mov    rsi,rbx
    0x2c5f15b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5f160: mov    rdi,rax
    0x2c5f163: mov    rsi,r13
    0x2c5f166: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5f16b: jmp    2c5f183
    0x2c5f16d: nop    DWORD PTR [rax]
    0x2c5f170: mov    rdi,r14
    0x2c5f173: mov    rsi,rbx
    0x2c5f176: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5f17b: mov    rdi,rax
    0x2c5f17e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5f183: add    rbx,0x1
    0x2c5f187: mov    rdi,r12
    0x2c5f18a: call   1f2d150 <Types::StaticArray<GameCore::UnitOperationTypes, 64ul>::size() const@plt>
    0x2c5f18f: mov    eax,eax
    0x2c5f191: cmp    rbx,rax
    0x2c5f194: jb     2c5f120
    0x2c5f196: pop    rbx
    0x2c5f197: pop    r12
    0x2c5f199: pop    r13
    0x2c5f19b: pop    r14
    0x2c5f19d: pop    r15
    0x2c5f19f: ret
    */
    throw "TODO: reconstruct 0x2c5f0f0";
}
// XP2 pending 0x2c5f210
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5f210: push   rbp
    0x2c5f211: push   r14
    0x2c5f213: push   rbx
    0x2c5f214: sub    rsp,0x10
    0x2c5f218: mov    rbx,rsi
    0x2c5f21b: mov    r14,rdi
    0x2c5f21e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5f226: lea    rsi,[rsp+0xc]
    0x2c5f22b: mov    rdi,rbx
    0x2c5f22e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5f233: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5f237: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c5f23c: mov    rdi,rbx
    0x2c5f23f: mov    esi,ebp
    0x2c5f241: mov    rdx,rax
    0x2c5f244: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c5f249: lea    rsi,[r14+0x110]
    0x2c5f250: mov    rdi,rbx
    0x2c5f253: call   1f49e00 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5f258: lea    rsi,[r14+0xc]
    0x2c5f25c: mov    rdi,rbx
    0x2c5f25f: call   1e332a0 <Serialization::OStream& Serialization::operator<< <GameCore::UnitOperationTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul> const&)@plt>
    0x2c5f264: mov    rax,rbx
    0x2c5f267: add    rsp,0x10
    0x2c5f26b: pop    rbx
    0x2c5f26c: pop    r14
    0x2c5f26e: pop    rbp
    0x2c5f26f: ret
    */
    throw "TODO: reconstruct 0x2c5f210";
}
// XP2 pending 0x2c5f270
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5f270: push   r14
    0x2c5f272: push   rbx
    0x2c5f273: sub    rsp,0x18
    0x2c5f277: mov    r14,rsi
    0x2c5f27a: mov    rbx,rdi
    0x2c5f27d: lea    rsi,[rsp+0xc]
    0x2c5f282: mov    rdi,r14
    0x2c5f285: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5f28a: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2c5f28f: mov    rdi,r14
    0x2c5f292: mov    rsi,rax
    0x2c5f295: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x2c5f29a: mov    DWORD PTR [rbx+0x8],eax
    0x2c5f29d: lea    rsi,[rbx+0x110]
    0x2c5f2a4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5f2a8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5f2b0: lea    rcx,[rsp+0x14]
    0x2c5f2b5: mov    rdi,r14
    0x2c5f2b8: mov    r8,rsi
    0x2c5f2bb: call   1e39580 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitOperationTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5f2c0: add    rbx,0xc
    0x2c5f2c4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5f2c8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5f2d0: lea    rcx,[rsp+0x10]
    0x2c5f2d5: mov    rdi,r14
    0x2c5f2d8: mov    rsi,rbx
    0x2c5f2db: mov    r8,rbx
    0x2c5f2de: call   1e5a9c0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitOperationTypes, 64ul>, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitOperationTypes, 64ul>&)@plt>
    0x2c5f2e3: mov    rax,r14
    0x2c5f2e6: add    rsp,0x18
    0x2c5f2ea: pop    rbx
    0x2c5f2eb: pop    r14
    0x2c5f2ed: ret
    */
    throw "TODO: reconstruct 0x2c5f270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionUnitPromotionTarget
// XP2 pending 0x2c5f380
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f380: push   rbx
    0x2c5f381: mov    rbx,rdi
    0x2c5f384: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f389: mov    rax,QWORD PTR [rip+0xeae920]        # 3b0dcb0 <vtable for GameCore::Congress::ResolutionUnitPromotionTarget+0x25b48>
    0x2c5f390: add    rax,0x10
    0x2c5f394: mov    QWORD PTR [rbx],rax
    0x2c5f397: add    rbx,0x110
    0x2c5f39e: mov    rdi,rbx
    0x2c5f3a1: pop    rbx
    0x2c5f3a2: jmp    1ef5a20 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f380";
}
// XP2 pending 0x2c62e20
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c62e20: mov    rax,QWORD PTR [rip+0xeaae89]        # 3b0dcb0 <vtable for GameCore::Congress::ResolutionUnitPromotionTarget+0x25b48>
    0x2c62e27: add    rax,0x10
    0x2c62e2b: mov    QWORD PTR [rdi],rax
    0x2c62e2e: add    rdi,0x110
    0x2c62e35: jmp    1f7dbd0 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c62e20";
}
// XP2 pending 0x2c59920
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c59920: push   r14
    0x2c59922: push   rbx
    0x2c59923: push   rax
    0x2c59924: mov    rbx,rsi
    0x2c59927: mov    r14,rdi
    0x2c5992a: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c5992f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c59932: mov    rdi,rax
    0x2c59935: call   1e8bd50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::Find(unsigned int) const@plt>
    0x2c5993a: test   rax,rax
    0x2c5993d: je     2c59954
    0x2c5993f: mov    rdi,rax
    0x2c59942: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59947: mov    rdi,r14
    0x2c5994a: mov    rsi,rax
    0x2c5994d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59952: jmp    2c5995c
    0x2c59954: mov    rdi,r14
    0x2c59957: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5995c: mov    rax,r14
    0x2c5995f: add    rsp,0x8
    0x2c59963: pop    rbx
    0x2c59964: pop    r14
    0x2c59966: ret
    */
    throw "TODO: reconstruct 0x2c59920";
}
// XP2 pending 0x2c59a80
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c59a80: push   rbp
    0x2c59a81: push   r15
    0x2c59a83: push   r14
    0x2c59a85: push   r13
    0x2c59a87: push   r12
    0x2c59a89: push   rbx
    0x2c59a8a: push   rax
    0x2c59a8b: mov    r14,rdx
    0x2c59a8e: mov    ebp,esi
    0x2c59a90: mov    rbx,rdi
    0x2c59a93: mov    rdi,r14
    0x2c59a96: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c59a9b: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59aa0: mov    r15,rax
    0x2c59aa3: add    rbx,0x110
    0x2c59aaa: movsxd rsi,ebp
    0x2c59aad: mov    rdi,rbx
    0x2c59ab0: call   1ede850 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c59ab5: mov    rbp,rax
    0x2c59ab8: mov    rdi,rbp
    0x2c59abb: call   1eb73f0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c59ac0: mov    rbx,rax
    0x2c59ac3: mov    rdi,rbp
    0x2c59ac6: call   1f62c00 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c59acb: mov    r12,rax
    0x2c59ace: cmp    rbx,r12
    0x2c59ad1: je     2c59b1e
    0x2c59ad3: mov    r13,rsp
    0x2c59ad6: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59ae0: mov    esi,DWORD PTR [rbx]
    0x2c59ae2: mov    rdi,r15
    0x2c59ae5: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59aea: test   rax,rax
    0x2c59aed: je     2c59b15
    0x2c59aef: mov    rdi,rax
    0x2c59af2: call   1ee9140 <GameCore::Definition::UnitPromotionClass::GetPromotionClassType() const@plt>
    0x2c59af7: mov    rdi,r13
    0x2c59afa: mov    rsi,rax
    0x2c59afd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59b02: mov    rdi,r14
    0x2c59b05: mov    rsi,r13
    0x2c59b08: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c59b0d: mov    rdi,r13
    0x2c59b10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59b15: add    rbx,0x4
    0x2c59b19: cmp    r12,rbx
    0x2c59b1c: jne    2c59ae0
    0x2c59b1e: add    rsp,0x8
    0x2c59b22: pop    rbx
    0x2c59b23: pop    r12
    0x2c59b25: pop    r13
    0x2c59b27: pop    r14
    0x2c59b29: pop    r15
    0x2c59b2b: pop    rbp
    0x2c59b2c: ret
    0x2c59b2d: mov    rbx,rax
    0x2c59b30: mov    rdi,rsp
    0x2c59b33: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59b38: mov    rdi,rbx
    0x2c59b3b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c59a80";
}
// XP2 pending 0x2c59b40
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c59b40: push   rbp
    0x2c59b41: push   r15
    0x2c59b43: push   r14
    0x2c59b45: push   r13
    0x2c59b47: push   r12
    0x2c59b49: push   rbx
    0x2c59b4a: push   rax
    0x2c59b4b: mov    r14,rdx
    0x2c59b4e: mov    ebp,esi
    0x2c59b50: mov    rbx,rdi
    0x2c59b53: mov    rdi,r14
    0x2c59b56: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c59b5b: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59b60: mov    r15,rax
    0x2c59b63: add    rbx,0x110
    0x2c59b6a: movsxd rsi,ebp
    0x2c59b6d: mov    rdi,rbx
    0x2c59b70: call   1ede850 <Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c59b75: mov    rbp,rax
    0x2c59b78: mov    rdi,rbp
    0x2c59b7b: call   1eb73f0 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c59b80: mov    rbx,rax
    0x2c59b83: mov    rdi,rbp
    0x2c59b86: call   1f62c00 <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c59b8b: mov    r12,rax
    0x2c59b8e: cmp    rbx,r12
    0x2c59b91: je     2c59bde
    0x2c59b93: mov    r13,rsp
    0x2c59b96: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c59ba0: mov    esi,DWORD PTR [rbx]
    0x2c59ba2: mov    rdi,r15
    0x2c59ba5: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59baa: test   rax,rax
    0x2c59bad: je     2c59bd5
    0x2c59baf: mov    rdi,rax
    0x2c59bb2: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59bb7: mov    rdi,r13
    0x2c59bba: mov    rsi,rax
    0x2c59bbd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c59bc2: mov    rdi,r14
    0x2c59bc5: mov    rsi,r13
    0x2c59bc8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c59bcd: mov    rdi,r13
    0x2c59bd0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59bd5: add    rbx,0x4
    0x2c59bd9: cmp    r12,rbx
    0x2c59bdc: jne    2c59ba0
    0x2c59bde: add    rsp,0x8
    0x2c59be2: pop    rbx
    0x2c59be3: pop    r12
    0x2c59be5: pop    r13
    0x2c59be7: pop    r14
    0x2c59be9: pop    r15
    0x2c59beb: pop    rbp
    0x2c59bec: ret
    0x2c59bed: mov    rbx,rax
    0x2c59bf0: mov    rdi,rsp
    0x2c59bf3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c59bf8: mov    rdi,rbx
    0x2c59bfb: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c59b40";
}
// XP2 pending 0x2c59db0
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c59db0: push   r15
    0x2c59db2: push   r14
    0x2c59db4: push   r13
    0x2c59db6: push   r12
    0x2c59db8: push   rbx
    0x2c59db9: mov    r14,rsi
    0x2c59dbc: mov    r12,rdi
    0x2c59dbf: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59dc4: mov    r15,rax
    0x2c59dc7: add    r12,0xc
    0x2c59dcb: mov    rdi,r12
    0x2c59dce: call   1ea4b50 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::size() const@plt>
    0x2c59dd3: test   eax,eax
    0x2c59dd5: je     2c59e56
    0x2c59dd7: xor    ebx,ebx
    0x2c59dd9: nop    DWORD PTR [rax+0x0]
    0x2c59de0: mov    rdi,r12
    0x2c59de3: mov    rsi,rbx
    0x2c59de6: call   1e3a7a0 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c59deb: cmp    DWORD PTR [rax],0xffffffff
    0x2c59dee: je     2c59e30
    0x2c59df0: mov    rdi,r12
    0x2c59df3: mov    rsi,rbx
    0x2c59df6: call   1e3a7a0 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c59dfb: mov    esi,DWORD PTR [rax]
    0x2c59dfd: mov    rdi,r15
    0x2c59e00: call   1f9a5d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass>::At(unsigned int) const@plt>
    0x2c59e05: test   rax,rax
    0x2c59e08: je     2c59e30
    0x2c59e0a: mov    rdi,rax
    0x2c59e0d: call   1e31a60 <GameCore::Definition::UnitPromotionClass::GetName() const@plt>
    0x2c59e12: mov    r13,rax
    0x2c59e15: mov    rdi,r14
    0x2c59e18: mov    rsi,rbx
    0x2c59e1b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59e20: mov    rdi,rax
    0x2c59e23: mov    rsi,r13
    0x2c59e26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c59e2b: jmp    2c59e43
    0x2c59e2d: nop    DWORD PTR [rax]
    0x2c59e30: mov    rdi,r14
    0x2c59e33: mov    rsi,rbx
    0x2c59e36: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c59e3b: mov    rdi,rax
    0x2c59e3e: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c59e43: add    rbx,0x1
    0x2c59e47: mov    rdi,r12
    0x2c59e4a: call   1ea4b50 <Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>::size() const@plt>
    0x2c59e4f: mov    eax,eax
    0x2c59e51: cmp    rbx,rax
    0x2c59e54: jb     2c59de0
    0x2c59e56: pop    rbx
    0x2c59e57: pop    r12
    0x2c59e59: pop    r13
    0x2c59e5b: pop    r14
    0x2c59e5d: pop    r15
    0x2c59e5f: ret
    */
    throw "TODO: reconstruct 0x2c59db0";
}
// XP2 pending 0x2c59ed0
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c59ed0: push   rbp
    0x2c59ed1: push   r14
    0x2c59ed3: push   rbx
    0x2c59ed4: sub    rsp,0x10
    0x2c59ed8: mov    rbx,rsi
    0x2c59edb: mov    r14,rdi
    0x2c59ede: mov    DWORD PTR [rsp+0xc],0x3
    0x2c59ee6: lea    rsi,[rsp+0xc]
    0x2c59eeb: mov    rdi,rbx
    0x2c59eee: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c59ef3: mov    ebp,DWORD PTR [r14+0x8]
    0x2c59ef7: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59efc: mov    rdi,rbx
    0x2c59eff: mov    esi,ebp
    0x2c59f01: mov    rdx,rax
    0x2c59f04: call   1eb01c0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x2c59f09: lea    rsi,[r14+0x110]
    0x2c59f10: mov    rdi,rbx
    0x2c59f13: call   1fb47d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c59f18: lea    rsi,[r14+0xc]
    0x2c59f1c: mov    rdi,rbx
    0x2c59f1f: call   1e397b0 <Serialization::OStream& Serialization::operator<< <GameCore::UnitPromotionClassTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul> const&)@plt>
    0x2c59f24: mov    rax,rbx
    0x2c59f27: add    rsp,0x10
    0x2c59f2b: pop    rbx
    0x2c59f2c: pop    r14
    0x2c59f2e: pop    rbp
    0x2c59f2f: ret
    */
    throw "TODO: reconstruct 0x2c59ed0";
}
// XP2 pending 0x2c59f30
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c59f30: push   r14
    0x2c59f32: push   rbx
    0x2c59f33: sub    rsp,0x18
    0x2c59f37: mov    r14,rsi
    0x2c59f3a: mov    rbx,rdi
    0x2c59f3d: lea    rsi,[rsp+0xc]
    0x2c59f42: mov    rdi,r14
    0x2c59f45: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c59f4a: call   1f1f8f0 <GameCore::Definitions::GetUnitPromotionClassDefinitions()@plt>
    0x2c59f4f: mov    rdi,r14
    0x2c59f52: mov    rsi,rax
    0x2c59f55: call   1f13670 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitPromotionClass> const&)@plt>
    0x2c59f5a: mov    DWORD PTR [rbx+0x8],eax
    0x2c59f5d: lea    rsi,[rbx+0x110]
    0x2c59f64: mov    edx,DWORD PTR [rsp+0xc]
    0x2c59f68: mov    DWORD PTR [rsp+0x14],0x2
    0x2c59f70: lea    rcx,[rsp+0x14]
    0x2c59f75: mov    rdi,r14
    0x2c59f78: mov    r8,rsi
    0x2c59f7b: call   1f6b2d0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::UnitPromotionClassTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c59f80: add    rbx,0xc
    0x2c59f84: mov    edx,DWORD PTR [rsp+0xc]
    0x2c59f88: mov    DWORD PTR [rsp+0x10],0x3
    0x2c59f90: lea    rcx,[rsp+0x10]
    0x2c59f95: mov    rdi,r14
    0x2c59f98: mov    rsi,rbx
    0x2c59f9b: mov    r8,rbx
    0x2c59f9e: call   1efa890 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::UnitPromotionClassTypes, 64ul>&)@plt>
    0x2c59fa3: mov    rax,r14
    0x2c59fa6: add    rsp,0x18
    0x2c59faa: pop    rbx
    0x2c59fab: pop    r14
    0x2c59fad: ret
    */
    throw "TODO: reconstruct 0x2c59f30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Congress::ResolutionYieldTarget
// XP2 pending 0x2c5f530
c6::congress::ResolutionTarget::ResolutionTarget() {
    /* XP2 assembly
    0x2c5f530: push   rbx
    0x2c5f531: mov    rbx,rdi
    0x2c5f534: call   1e43640 <GameCore::Congress::ResolutionTarget::ResolutionTarget()@plt>
    0x2c5f539: mov    rax,QWORD PTR [rip+0xec1c20]        # 3b21160 <vtable for GameCore::Congress::ResolutionYieldTarget+0x38158>
    0x2c5f540: add    rax,0x10
    0x2c5f544: mov    QWORD PTR [rbx],rax
    0x2c5f547: add    rbx,0x110
    0x2c5f54e: mov    rdi,rbx
    0x2c5f551: pop    rbx
    0x2c5f552: jmp    1e49720 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c5f530";
}
// XP2 pending 0x2c63960
c6::congress::ResolutionTarget::~ResolutionTarget() {
    /* XP2 assembly
    0x2c63960: mov    rax,QWORD PTR [rip+0xebd7f9]        # 3b21160 <vtable for GameCore::Congress::ResolutionYieldTarget+0x38158>
    0x2c63967: add    rax,0x10
    0x2c6396b: mov    QWORD PTR [rdi],rax
    0x2c6396e: add    rdi,0x110
    0x2c63975: jmp    1e333a0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::~StaticArray()@plt>
    */
    throw "TODO: reconstruct 0x2c63960";
}
// XP2 pending 0x2c5d790
String::Basic c6::congress::ResolutionTarget::GetTargetStringForUI() const {
    /* XP2 assembly
    0x2c5d790: push   r14
    0x2c5d792: push   rbx
    0x2c5d793: push   rax
    0x2c5d794: mov    rbx,rsi
    0x2c5d797: mov    r14,rdi
    0x2c5d79a: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d79f: mov    esi,DWORD PTR [rbx+0x8]
    0x2c5d7a2: mov    rdi,rax
    0x2c5d7a5: call   1ecb780 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::Find(unsigned int) const@plt>
    0x2c5d7aa: test   rax,rax
    0x2c5d7ad: je     2c5d7c4
    0x2c5d7af: mov    rdi,rax
    0x2c5d7b2: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5d7b7: mov    rdi,r14
    0x2c5d7ba: mov    rsi,rax
    0x2c5d7bd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d7c2: jmp    2c5d7cc
    0x2c5d7c4: mov    rdi,r14
    0x2c5d7c7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2c5d7cc: mov    rax,r14
    0x2c5d7cf: add    rsp,0x8
    0x2c5d7d3: pop    rbx
    0x2c5d7d4: pop    r14
    0x2c5d7d6: ret
    */
    throw "TODO: reconstruct 0x2c5d790";
}
// XP2 pending 0x2c5d8f0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStrings(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5d8f0: push   rbp
    0x2c5d8f1: push   r15
    0x2c5d8f3: push   r14
    0x2c5d8f5: push   r13
    0x2c5d8f7: push   r12
    0x2c5d8f9: push   rbx
    0x2c5d8fa: push   rax
    0x2c5d8fb: mov    r14,rdx
    0x2c5d8fe: mov    ebp,esi
    0x2c5d900: mov    rbx,rdi
    0x2c5d903: mov    rdi,r14
    0x2c5d906: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d90b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d910: mov    r15,rax
    0x2c5d913: add    rbx,0x110
    0x2c5d91a: movsxd rsi,ebp
    0x2c5d91d: mov    rdi,rbx
    0x2c5d920: call   1efceb0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d925: mov    rbp,rax
    0x2c5d928: mov    rdi,rbp
    0x2c5d92b: call   1e65470 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d930: mov    rbx,rax
    0x2c5d933: mov    rdi,rbp
    0x2c5d936: call   1fa1b60 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d93b: mov    r12,rax
    0x2c5d93e: cmp    rbx,r12
    0x2c5d941: je     2c5d98e
    0x2c5d943: mov    r13,rsp
    0x2c5d946: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5d950: mov    esi,DWORD PTR [rbx]
    0x2c5d952: mov    rdi,r15
    0x2c5d955: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5d95a: test   rax,rax
    0x2c5d95d: je     2c5d985
    0x2c5d95f: mov    rdi,rax
    0x2c5d962: call   1e0fa60 <GameCore::Definition::Yield::GetYieldType() const@plt>
    0x2c5d967: mov    rdi,r13
    0x2c5d96a: mov    rsi,rax
    0x2c5d96d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5d972: mov    rdi,r14
    0x2c5d975: mov    rsi,r13
    0x2c5d978: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5d97d: mov    rdi,r13
    0x2c5d980: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d985: add    rbx,0x4
    0x2c5d989: cmp    r12,rbx
    0x2c5d98c: jne    2c5d950
    0x2c5d98e: add    rsp,0x8
    0x2c5d992: pop    rbx
    0x2c5d993: pop    r12
    0x2c5d995: pop    r13
    0x2c5d997: pop    r14
    0x2c5d999: pop    r15
    0x2c5d99b: pop    rbp
    0x2c5d99c: ret
    0x2c5d99d: mov    rbx,rax
    0x2c5d9a0: mov    rdi,rsp
    0x2c5d9a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5d9a8: mov    rdi,rbx
    0x2c5d9ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5d8f0";
}
// XP2 pending 0x2c5d9b0
void c6::congress::ResolutionTarget::GetPossibleResolutionTargetStringsForUI(GameCore::PlayerTypes player, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const {
    /* XP2 assembly
    0x2c5d9b0: push   rbp
    0x2c5d9b1: push   r15
    0x2c5d9b3: push   r14
    0x2c5d9b5: push   r13
    0x2c5d9b7: push   r12
    0x2c5d9b9: push   rbx
    0x2c5d9ba: push   rax
    0x2c5d9bb: mov    r14,rdx
    0x2c5d9be: mov    ebp,esi
    0x2c5d9c0: mov    rbx,rdi
    0x2c5d9c3: mov    rdi,r14
    0x2c5d9c6: call   1ef0490 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2c5d9cb: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5d9d0: mov    r15,rax
    0x2c5d9d3: add    rbx,0x110
    0x2c5d9da: movsxd rsi,ebp
    0x2c5d9dd: mov    rdi,rbx
    0x2c5d9e0: call   1efceb0 <Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>::operator[](unsigned long) const@plt>
    0x2c5d9e5: mov    rbp,rax
    0x2c5d9e8: mov    rdi,rbp
    0x2c5d9eb: call   1e65470 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2c5d9f0: mov    rbx,rax
    0x2c5d9f3: mov    rdi,rbp
    0x2c5d9f6: call   1fa1b60 <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2c5d9fb: mov    r12,rax
    0x2c5d9fe: cmp    rbx,r12
    0x2c5da01: je     2c5da4e
    0x2c5da03: mov    r13,rsp
    0x2c5da06: cs nop WORD PTR [rax+rax*1+0x0]
    0x2c5da10: mov    esi,DWORD PTR [rbx]
    0x2c5da12: mov    rdi,r15
    0x2c5da15: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5da1a: test   rax,rax
    0x2c5da1d: je     2c5da45
    0x2c5da1f: mov    rdi,rax
    0x2c5da22: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5da27: mov    rdi,r13
    0x2c5da2a: mov    rsi,rax
    0x2c5da2d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2c5da32: mov    rdi,r14
    0x2c5da35: mov    rsi,r13
    0x2c5da38: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2c5da3d: mov    rdi,r13
    0x2c5da40: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5da45: add    rbx,0x4
    0x2c5da49: cmp    r12,rbx
    0x2c5da4c: jne    2c5da10
    0x2c5da4e: add    rsp,0x8
    0x2c5da52: pop    rbx
    0x2c5da53: pop    r12
    0x2c5da55: pop    r13
    0x2c5da57: pop    r14
    0x2c5da59: pop    r15
    0x2c5da5b: pop    rbp
    0x2c5da5c: ret
    0x2c5da5d: mov    rbx,rax
    0x2c5da60: mov    rdi,rsp
    0x2c5da63: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2c5da68: mov    rdi,rbx
    0x2c5da6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2c5d9b0";
}
// XP2 pending 0x2c5dc20
void c6::congress::ResolutionTarget::GetChosenTargetNames(Types::StaticArray<String::BasicT<String::BasicStringAlloc, ASCII>, 64> & output) const {
    /* XP2 assembly
    0x2c5dc20: push   r15
    0x2c5dc22: push   r14
    0x2c5dc24: push   r13
    0x2c5dc26: push   r12
    0x2c5dc28: push   rbx
    0x2c5dc29: mov    r14,rsi
    0x2c5dc2c: mov    r12,rdi
    0x2c5dc2f: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5dc34: mov    r15,rax
    0x2c5dc37: add    r12,0xc
    0x2c5dc3b: mov    rdi,r12
    0x2c5dc3e: call   1f8c2f0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::size() const@plt>
    0x2c5dc43: test   eax,eax
    0x2c5dc45: je     2c5dcc6
    0x2c5dc47: xor    ebx,ebx
    0x2c5dc49: nop    DWORD PTR [rax+0x0]
    0x2c5dc50: mov    rdi,r12
    0x2c5dc53: mov    rsi,rbx
    0x2c5dc56: call   1e098b0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5dc5b: cmp    DWORD PTR [rax],0xffffffff
    0x2c5dc5e: je     2c5dca0
    0x2c5dc60: mov    rdi,r12
    0x2c5dc63: mov    rsi,rbx
    0x2c5dc66: call   1e098b0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::operator[](unsigned long) const@plt>
    0x2c5dc6b: mov    esi,DWORD PTR [rax]
    0x2c5dc6d: mov    rdi,r15
    0x2c5dc70: call   1e7e6c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(unsigned int) const@plt>
    0x2c5dc75: test   rax,rax
    0x2c5dc78: je     2c5dca0
    0x2c5dc7a: mov    rdi,rax
    0x2c5dc7d: call   1e13630 <GameCore::Definition::Yield::GetName() const@plt>
    0x2c5dc82: mov    r13,rax
    0x2c5dc85: mov    rdi,r14
    0x2c5dc88: mov    rsi,rbx
    0x2c5dc8b: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5dc90: mov    rdi,rax
    0x2c5dc93: mov    rsi,r13
    0x2c5dc96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2c5dc9b: jmp    2c5dcb3
    0x2c5dc9d: nop    DWORD PTR [rax]
    0x2c5dca0: mov    rdi,r14
    0x2c5dca3: mov    rsi,rbx
    0x2c5dca6: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x2c5dcab: mov    rdi,rax
    0x2c5dcae: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2c5dcb3: add    rbx,0x1
    0x2c5dcb7: mov    rdi,r12
    0x2c5dcba: call   1f8c2f0 <Types::StaticArray<GameCore::YieldTypes, 64ul>::size() const@plt>
    0x2c5dcbf: mov    eax,eax
    0x2c5dcc1: cmp    rbx,rax
    0x2c5dcc4: jb     2c5dc50
    0x2c5dcc6: pop    rbx
    0x2c5dcc7: pop    r12
    0x2c5dcc9: pop    r13
    0x2c5dccb: pop    r14
    0x2c5dccd: pop    r15
    0x2c5dccf: ret
    */
    throw "TODO: reconstruct 0x2c5dc20";
}
// XP2 pending 0x2c5dd40
Serialization::OStream & c6::congress::ResolutionTarget::Write(Serialization::OStream & saveTo) const {
    /* XP2 assembly
    0x2c5dd40: push   rbp
    0x2c5dd41: push   r14
    0x2c5dd43: push   rbx
    0x2c5dd44: sub    rsp,0x10
    0x2c5dd48: mov    rbx,rsi
    0x2c5dd4b: mov    r14,rdi
    0x2c5dd4e: mov    DWORD PTR [rsp+0xc],0x3
    0x2c5dd56: lea    rsi,[rsp+0xc]
    0x2c5dd5b: mov    rdi,rbx
    0x2c5dd5e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c5dd63: mov    ebp,DWORD PTR [r14+0x8]
    0x2c5dd67: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5dd6c: mov    rdi,rbx
    0x2c5dd6f: mov    esi,ebp
    0x2c5dd71: mov    rdx,rax
    0x2c5dd74: call   1f8fcd0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x2c5dd79: lea    rsi,[r14+0x110]
    0x2c5dd80: mov    rdi,rbx
    0x2c5dd83: call   1fb4aa0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>(Serialization::OStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul> const&)@plt>
    0x2c5dd88: lea    rsi,[r14+0xc]
    0x2c5dd8c: mov    rdi,rbx
    0x2c5dd8f: call   1eb0520 <Serialization::OStream& Serialization::operator<< <GameCore::YieldTypes, 64ul>(Serialization::OStream&, Types::StaticArray<GameCore::YieldTypes, 64ul> const&)@plt>
    0x2c5dd94: mov    rax,rbx
    0x2c5dd97: add    rsp,0x10
    0x2c5dd9b: pop    rbx
    0x2c5dd9c: pop    r14
    0x2c5dd9e: pop    rbp
    0x2c5dd9f: ret
    */
    throw "TODO: reconstruct 0x2c5dd40";
}
// XP2 pending 0x2c5dda0
Serialization::IStream & c6::congress::ResolutionTarget::Read(Serialization::IStream & loadFrom) {
    /* XP2 assembly
    0x2c5dda0: push   r14
    0x2c5dda2: push   rbx
    0x2c5dda3: sub    rsp,0x18
    0x2c5dda7: mov    r14,rsi
    0x2c5ddaa: mov    rbx,rdi
    0x2c5ddad: lea    rsi,[rsp+0xc]
    0x2c5ddb2: mov    rdi,r14
    0x2c5ddb5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c5ddba: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2c5ddbf: mov    rdi,r14
    0x2c5ddc2: mov    rsi,rax
    0x2c5ddc5: call   1e7f250 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield> const&)@plt>
    0x2c5ddca: mov    DWORD PTR [rbx+0x8],eax
    0x2c5ddcd: lea    rsi,[rbx+0x110]
    0x2c5ddd4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ddd8: mov    DWORD PTR [rsp+0x14],0x2
    0x2c5dde0: lea    rcx,[rsp+0x14]
    0x2c5dde5: mov    rdi,r14
    0x2c5dde8: mov    r8,rsi
    0x2c5ddeb: call   1e62ff0 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&>(Serialization::IStream&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&, int, int&&, Types::StaticArray<Types::Vector<GameCore::YieldTypes, Types::LinearAlloc::Default<1u, 0u> >, 64ul>&)@plt>
    0x2c5ddf0: add    rbx,0xc
    0x2c5ddf4: mov    edx,DWORD PTR [rsp+0xc]
    0x2c5ddf8: mov    DWORD PTR [rsp+0x10],0x3
    0x2c5de00: lea    rcx,[rsp+0x10]
    0x2c5de05: mov    rdi,r14
    0x2c5de08: mov    rsi,rbx
    0x2c5de0b: mov    r8,rbx
    0x2c5de0e: call   1e0e040 <Serialization::IStream& Serialization::ReadVersioned<Types::StaticArray<GameCore::YieldTypes, 64ul>, Types::StaticArray<GameCore::YieldTypes, 64ul>&>(Serialization::IStream&, Types::StaticArray<GameCore::YieldTypes, 64ul>&, int, int&&, Types::StaticArray<GameCore::YieldTypes, 64ul>&)@plt>
    0x2c5de13: mov    rax,r14
    0x2c5de16: add    rsp,0x18
    0x2c5de1a: pop    rbx
    0x2c5de1b: pop    r14
    0x2c5de1d: ret
    */
    throw "TODO: reconstruct 0x2c5dda0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>
// XP2 pending 0x22472f0
c6::congress::Manager::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x22472f0: xorps  xmm0,xmm0
    0x22472f3: movups XMMWORD PTR [rdi+0x20],xmm0
    0x22472f7: movups XMMWORD PTR [rdi+0x10],xmm0
    0x22472fb: movups XMMWORD PTR [rdi],xmm0
    0x22472fe: ret
    */
    throw "TODO: reconstruct 0x22472f0";
}
// XP2 pending 0x2248230
c6::congress::Manager::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2248230: push   rbx
    0x2248231: mov    rbx,rdi
    0x2248234: call   1fb76f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::clear()@plt>
    0x2248239: lea    rdi,[rbx+0x18]
    0x224823d: call   1e42660 <std::__1::__vector_base<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::~__vector_base()@plt>
    0x2248242: mov    rdi,rbx
    0x2248245: pop    rbx
    0x2248246: jmp    1e42660 <std::__1::__vector_base<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2248230";
}
// XP2 pending 0x22a4420
void c6::congress::Manager::clear() {
    /* XP2 assembly
    0x22a4420: push   r15
    0x22a4422: push   r14
    0x22a4424: push   rbx
    0x22a4425: mov    r14,rdi
    0x22a4428: mov    rbx,QWORD PTR [r14]
    0x22a442b: mov    r15,QWORD PTR [r14+0x8]
    0x22a442f: cmp    rbx,r15
    0x22a4432: je     22a4457
    0x22a4434: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a4440: mov    rdi,QWORD PTR [rbx]
    0x22a4443: test   rdi,rdi
    0x22a4446: je     22a444e
    0x22a4448: mov    rax,QWORD PTR [rdi]
    0x22a444b: call   QWORD PTR [rax+0x8]
    0x22a444e: add    rbx,0x8
    0x22a4452: cmp    r15,rbx
    0x22a4455: jne    22a4440
    0x22a4457: mov    rax,QWORD PTR [r14]
    0x22a445a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a445e: mov    QWORD PTR [r14+0x8],rax
    0x22a4462: mov    QWORD PTR [r14+0x20],rcx
    0x22a4466: pop    rbx
    0x22a4467: pop    r14
    0x22a4469: pop    r15
    0x22a446b: ret
    */
    throw "TODO: reconstruct 0x22a4420";
}
// XP2 pending 0x22fc170
void c6::congress::Manager::reserve(uint32_t count) {
    /* XP2 assembly
    0x22fc170: push   r14
    0x22fc172: push   rbx
    0x22fc173: push   rax
    0x22fc174: mov    rbx,rdi
    0x22fc177: mov    r14d,esi
    0x22fc17a: mov    rsi,r14
    0x22fc17d: call   1e3ab50 <std::__1::vector<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::reserve(unsigned long)@plt>
    0x22fc182: add    rbx,0x18
    0x22fc186: mov    rdi,rbx
    0x22fc189: mov    rsi,r14
    0x22fc18c: add    rsp,0x8
    0x22fc190: pop    rbx
    0x22fc191: pop    r14
    0x22fc193: jmp    1e3ab50 <std::__1::vector<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x22fc170";
}
// XP2 pending 0x22fc1b0
void c6::congress::Manager::push_back(GameCore::Definition::Resolution * value) {
    /* XP2 assembly
    0x22fc1b0: push   r14
    0x22fc1b2: push   rbx
    0x22fc1b3: push   rax
    0x22fc1b4: mov    rbx,rdi
    0x22fc1b7: mov    QWORD PTR [rsp],rsi
    0x22fc1bb: test   rsi,rsi
    0x22fc1be: je     22fc208
    0x22fc1c0: mov    rax,QWORD PTR [rbx+0x8]
    0x22fc1c4: cmp    rax,QWORD PTR [rbx+0x10]
    0x22fc1c8: jae    22fc1d8
    0x22fc1ca: mov    rcx,QWORD PTR [rsp]
    0x22fc1ce: mov    QWORD PTR [rax],rcx
    0x22fc1d1: add    QWORD PTR [rbx+0x8],0x8
    0x22fc1d6: jmp    22fc1e3
    0x22fc1d8: mov    rsi,rsp
    0x22fc1db: mov    rdi,rbx
    0x22fc1de: call   1ed08b0 <void std::__1::vector<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::__emplace_back_slow_path<GameCore::Definition::Resolution*&>(GameCore::Definition::Resolution*&)@plt>
    0x22fc1e3: mov    rdi,QWORD PTR [rbx+0x18]
    0x22fc1e7: mov    rsi,QWORD PTR [rbx+0x20]
    0x22fc1eb: lea    rbx,[rbx+0x18]
    0x22fc1ef: mov    r14,rsp
    0x22fc1f2: mov    rdx,r14
    0x22fc1f5: call   1f7c8e0 <std::__1::__wrap_iter<GameCore::Definition::Resolution**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Resolution**>, GameCore::Definition::Resolution*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::push_back(GameCore::Definition::Resolution*)::{lambda(GameCore::Definition::Resolution const*, GameCore::Definition::Resolution const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Resolution**>, std::__1::__wrap_iter<GameCore::Definition::Resolution**>, GameCore::Definition::Resolution* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::push_back(GameCore::Definition::Resolution*)::{lambda(GameCore::Definition::Resolution const*, GameCore::Definition::Resolution const*)#1})@plt>
    0x22fc1fa: mov    rdi,rbx
    0x22fc1fd: mov    rsi,rax
    0x22fc200: mov    rdx,r14
    0x22fc203: call   1e1b610 <std::__1::__wrap_iter<GameCore::Definition::Resolution**> std::__1::vector<GameCore::Definition::Resolution*, std::__1::allocator<GameCore::Definition::Resolution*> >::emplace<GameCore::Definition::Resolution*&>(std::__1::__wrap_iter<GameCore::Definition::Resolution* const*>, GameCore::Definition::Resolution*&)@plt>
    0x22fc208: add    rsp,0x8
    0x22fc20c: pop    rbx
    0x22fc20d: pop    r14
    0x22fc20f: ret
    */
    throw "TODO: reconstruct 0x22fc1b0";
}
// XP2 pending 0x231dcd0
c6::congress::Manager::iterator c6::congress::Manager::begin() {
    /* XP2 assembly
    0x231dcd0: mov    rax,QWORD PTR [rdi]
    0x231dcd3: ret
    */
    throw "TODO: reconstruct 0x231dcd0";
}
// XP2 pending 0x203d630
c6::congress::Manager::const_iterator c6::congress::Manager::begin() const {
    /* XP2 assembly
    0x203d630: mov    rax,QWORD PTR [rdi]
    0x203d633: ret
    */
    throw "TODO: reconstruct 0x203d630";
}
// XP2 pending 0x231dce0
c6::congress::Manager::iterator c6::congress::Manager::end() {
    /* XP2 assembly
    0x231dce0: mov    rax,QWORD PTR [rdi+0x8]
    0x231dce4: ret
    */
    throw "TODO: reconstruct 0x231dce0";
}
// XP2 pending 0x203d640
c6::congress::Manager::const_iterator c6::congress::Manager::end() const {
    /* XP2 assembly
    0x203d640: mov    rax,QWORD PTR [rdi+0x8]
    0x203d644: ret
    */
    throw "TODO: reconstruct 0x203d640";
}
// XP2 pending 0x210e3d0
const GameCore::Definition::Resolution * c6::congress::Manager::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210e3d0: push   rbp
    0x210e3d1: push   r15
    0x210e3d3: push   r14
    0x210e3d5: push   rbx
    0x210e3d6: push   rax
    0x210e3d7: mov    r15d,esi
    0x210e3da: mov    rbx,QWORD PTR [rdi]
    0x210e3dd: mov    rbp,QWORD PTR [rdi+0x8]
    0x210e3e1: xor    r14d,r14d
    0x210e3e4: cmp    rbx,rbp
    0x210e3e7: je     210e40b
    0x210e3e9: nop    DWORD PTR [rax+0x0]
    0x210e3f0: mov    rdi,QWORD PTR [rbx]
    0x210e3f3: call   1ebe5e0 <GameCore::Definition::Resolution::GetDatabaseRowId() const@plt>
    0x210e3f8: cmp    eax,r15d
    0x210e3fb: je     210e408
    0x210e3fd: add    rbx,0x8
    0x210e401: cmp    rbp,rbx
    0x210e404: jne    210e3f0
    0x210e406: jmp    210e40b
    0x210e408: mov    r14,QWORD PTR [rbx]
    0x210e40b: mov    rax,r14
    0x210e40e: add    rsp,0x8
    0x210e412: pop    rbx
    0x210e413: pop    r14
    0x210e415: pop    r15
    0x210e417: pop    rbp
    0x210e418: ret
    */
    throw "TODO: reconstruct 0x210e3d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Resolution
// XP2 pending 0x226b060
c6::congress::ResolutionDefinition::ResolutionDefinition() {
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
    throw "TODO: reconstruct 0x226b060";
}
// XP2 pending 0x227f9e0
c6::congress::ResolutionDefinition::~ResolutionDefinition() {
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
    throw "TODO: reconstruct 0x227f9e0";
}
// XP2 pending 0x227fa80
c6::congress::ResolutionDefinition::~ResolutionDefinition() {
    /* XP2 assembly
    0x227fa80: push   rbx
    0x227fa81: mov    rbx,rdi
    0x227fa84: call   1e5e110 <GameCore::Definition::Resolution::~Resolution()@plt>
    0x227fa89: mov    rdi,rbx
    0x227fa8c: pop    rbx
    0x227fa8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x227fa80";
}
// XP2 pending 0x210e420
int32 c6::congress::ResolutionDefinition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210e420: mov    eax,DWORD PTR [rdi+0x10]
    0x210e423: ret
    */
    throw "TODO: reconstruct 0x210e420";
}
// XP2 pending 0x226b1e0
void c6::congress::ResolutionDefinition::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x226b1e0: mov    DWORD PTR [rdi+0x10],esi
    0x226b1e3: ret
    */
    throw "TODO: reconstruct 0x226b1e0";
}
// XP2 pending 0x22fc1a0
void c6::congress::ResolutionDefinition::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22fc1a0: mov    DWORD PTR [rdi+0x14],esi
    0x22fc1a3: ret
    */
    throw "TODO: reconstruct 0x22fc1a0";
}
// XP2 pending 0x2214980
void c6::congress::ResolutionDefinition::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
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
    throw "TODO: reconstruct 0x2214980";
}
// XP2 pending 0x2037af0
uint32 c6::congress::ResolutionDefinition::GetAITargetChooserHash() const {
    /* XP2 assembly
    0x2037af0: mov    eax,DWORD PTR [rdi+0x20]
    0x2037af3: ret
    */
    throw "TODO: reconstruct 0x2037af0";
}
// XP2 pending 0x22149e0
void c6::congress::ResolutionDefinition::SetAITargetChooser(const char * aITargetChooser) {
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
    throw "TODO: reconstruct 0x22149e0";
}
// XP2 pending 0x2214a60
void c6::congress::ResolutionDefinition::SetEarliestEra(const char * earliestEra) {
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
    throw "TODO: reconstruct 0x2214a60";
}
// XP2 pending 0x280cd60
const char * c6::congress::ResolutionDefinition::GetEffect1Description() const {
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
    throw "TODO: reconstruct 0x280cd60";
}
// XP2 pending 0x2214ae0
void c6::congress::ResolutionDefinition::SetEffect1Description(const char * effect1Description) {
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
    throw "TODO: reconstruct 0x2214ae0";
}
// XP2 pending 0x280cd90
const char * c6::congress::ResolutionDefinition::GetEffect2Description() const {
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
    throw "TODO: reconstruct 0x280cd90";
}
// XP2 pending 0x2214b40
void c6::congress::ResolutionDefinition::SetEffect2Description(const char * effect2Description) {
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
    throw "TODO: reconstruct 0x2214b40";
}
// XP2 pending 0x226b1f0
void c6::congress::ResolutionDefinition::SetIsInjectionOnly(bool injectionOnly) {
    /* XP2 assembly
    0x226b1f0: mov    al,BYTE PTR [rdi+0xb8]
    0x226b1f6: and    al,0xfe
    0x226b1f8: or     al,sil
    0x226b1fb: mov    BYTE PTR [rdi+0xb8],al
    0x226b201: ret
    */
    throw "TODO: reconstruct 0x226b1f0";
}
// XP2 pending 0x2214bb0
void c6::congress::ResolutionDefinition::SetLatestEra(const char * latestEra) {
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
    throw "TODO: reconstruct 0x2214bb0";
}
// XP2 pending 0x295e110
const char * c6::congress::ResolutionDefinition::GetName() const {
    /* XP2 assembly
    0x295e110: add    rdi,0x30
    0x295e114: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x295e110";
}
// XP2 pending 0x2214c30
void c6::congress::ResolutionDefinition::SetName(const char * name) {
    /* XP2 assembly
    0x2214c30: add    rdi,0x30
    0x2214c34: test   rsi,rsi
    0x2214c37: je     2214c3e
    0x2214c39: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2214c3e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x2214c30";
}
// XP2 pending 0x280cd30
uint32 c6::congress::ResolutionDefinition::GetResolutionTypeHash() const {
    /* XP2 assembly
    0x280cd30: mov    eax,DWORD PTR [rdi+0x18]
    0x280cd33: ret
    */
    throw "TODO: reconstruct 0x280cd30";
}
// XP2 pending 0x2214c50
void c6::congress::ResolutionDefinition::SetResolutionType(const char * resolutionType) {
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
    throw "TODO: reconstruct 0x2214c50";
}
// XP2 pending 0x2214c90
void c6::congress::ResolutionDefinition::SetTargetKind(const char * targetKind) {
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
    throw "TODO: reconstruct 0x2214c90";
}
// XP2 pending 0x2214cd0
void c6::congress::ResolutionDefinition::SetValidationLua(const char * validationLua) {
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
    throw "TODO: reconstruct 0x2214cd0";
}
// XP2 pending 0x231f4e0
void c6::congress::ResolutionDefinition::SetAiChangeCollectionReference(GameCore::Definition::CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    /* XP2 assembly
    0x231f4e0: add    rdi,0xc0
    0x231f4e7: jmp    1e7c4f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CongressAiChange>&&)@plt>
    */
    throw "TODO: reconstruct 0x231f4e0";
}
// XP2 pending 0x231f7d0
void c6::congress::ResolutionDefinition::SetEffects(GameCore::Definition::ResolutionEffectReferenceCollection && effects) {
    /* XP2 assembly
    0x231f7d0: add    rdi,0xd8
    0x231f7d7: jmp    1eaf900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ResolutionEffect>&&)@plt>
    */
    throw "TODO: reconstruct 0x231f7d0";
}
// XP2 pending 0x231dcf0
void c6::congress::ResolutionDefinition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231dcf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Emergency::Instance
// XP2 pending 0x2938ee0
c6::congress::Emergency::~Emergency() {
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
    throw "TODO: reconstruct 0x2938ee0";
}
// XP2 pending 0x2939c50
GameCore::Emergency::Instance & c6::congress::Emergency::operator=(const GameCore::Emergency::Instance &) {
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
    throw "TODO: reconstruct 0x2939c50";
}
// XP2 pending 0x21d5ab0
Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator c6::congress::Emergency::begin() const {
    /* XP2 assembly
    0x21d5ab0: add    rdi,0x30
    0x21d5ab4: jmp    1ebcf70 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    */
    throw "TODO: reconstruct 0x21d5ab0";
}
// XP2 pending 0x21d5ac0
Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >::const_iterator c6::congress::Emergency::end() const {
    /* XP2 assembly
    0x21d5ac0: add    rdi,0x30
    0x21d5ac4: jmp    1f1a920 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    */
    throw "TODO: reconstruct 0x21d5ac0";
}
// XP2 pending 0x272ecf0
bool c6::congress::Emergency::GetStatus(uint uIndex) const {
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
    throw "TODO: reconstruct 0x272ecf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Congress
// XP2 pending 0x2a65ae0
GameCore::Player::Congress * c6::congress::Player::Create() {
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
    throw "TODO: reconstruct 0x2a65ae0";
}
// XP2 pending 0x2a65b50
c6::congress::Player::Player() {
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
    throw "TODO: reconstruct 0x2a65b50";
}
// XP2 pending 0x2a66320
c6::congress::Player::~Player() {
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
    throw "TODO: reconstruct 0x2a66320";
}
// XP2 pending 0x2a66430
c6::congress::Player::~Player() {
    /* XP2 assembly
    0x2a66430: push   rbx
    0x2a66431: mov    rbx,rdi
    0x2a66434: call   1f69ce0 <GameCore::Player::Congress::~Congress()@plt>
    0x2a66439: mov    rdi,rbx
    0x2a6643c: pop    rbx
    0x2a6643d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a66430";
}
// XP2 pending 0x2a66f70
AutoVariableString c6::congress::Player::toString() const {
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
    throw "TODO: reconstruct 0x2a66f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement
// XP2 pending 0x2c547a0
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2c547a0: mov    QWORD PTR [rdi],0x0
    0x2c547a7: ret
    */
    throw "TODO: reconstruct 0x2c547a0";
}
// XP2 pending 0x2c54920
GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::ResolutionTypes, 1>::WeightedElement & source) {
    /* XP2 assembly
    0x2c54920: mov    eax,DWORD PTR [rsi]
    0x2c54922: mov    DWORD PTR [rdi],eax
    0x2c54924: mov    eax,DWORD PTR [rsi+0x4]
    0x2c54927: mov    DWORD PTR [rdi+0x4],eax
    0x2c5492a: ret
    */
    throw "TODO: reconstruct 0x2c54920";
}
#endif // XP2 scaffold
