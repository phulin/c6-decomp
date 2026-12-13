#include "c6/congress.hpp"

#include "c6/civics.hpp"
#include "c6/climate.hpp"
#include "c6/emergency.hpp"
#include "c6/policies.hpp"
#include "c6/trade.hpp"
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
        auto percent = add(100, p.suzerain_multiplier);
        if (minor.bonus != -1) percent = add(percent, lookup(p.bonus_percent, minor.bonus));
        total = add(total, mul(percent, rules.suzerain) / 100);
    }
    return total;
}

// Linux XP2 RVA 0x2c4aa80
Int Manager::CalculateGrievancesFavor(Int id) const {
    Int balance = rules.grievances_start;
    for (Int other : alive_majors) {
        if (other != id) balance = sub(balance, lookup(players.at(other).grievances_from, id));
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
    step(Source::extra, extra_favor);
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
            if (rate > 0) amount = add(amount, mul(rate, lookup(slot_counts, slot)));
        }
        if (amount > 0) step(Source::government, amount);
    }
    step(Source::trade, manager.routes
        ? manager.routes->players.at(id).CalcFavorPerTurnFromTradePartners(*manager.routes, manager.favor_per_partner)
        : trade);
    step(Source::alliances, alliances);
    step(Source::delegation, delegation);
    step(Source::embassy, embassy);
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
    switch (kind) {
        case TargetKind::player:
        case TargetKind::religion:
        case TargetKind::resource:
        case TargetKind::promotion_class:
        case TargetKind::district:
        case TargetKind::policy:
        case TargetKind::government:
        case TargetKind::project:
        case TargetKind::great_work_object:
        case TargetKind::great_person_class:
        case TargetKind::minor_civ_bonus:
        case TargetKind::governor:
        case TargetKind::yield:
        case TargetKind::building:
        case TargetKind::feature:
        case TargetKind::unit_operation:
            target = std::make_shared<ResolutionTarget>(kind);
            break;
        default: break; // Unrecognized hashes leave the previous shared target intact.
    }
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

// Linux XP2 RVA 0x2c4e570
bool Discussion::IsVotingAllowed(Hash segment) const {
    return segment == Congress::regular || segment == Congress::special;
}

// Linux XP2 RVA 0x2c4e310
bool Discussion::HasPlayerInteractedWith(Int player, Hash segment) const {
    return !IsVotingAllowed(segment) || (in_range(player) && votes[player] != 0);
}

// Linux XP2 RVA 0x280cf20
Int Discussion::GetPlayerVotes(Int player) const {
    return in_range(player) ? votes[player] : 0;
}

// Linux XP2 RVA 0x2c4e380
bool Discussion::SetPlayerVotes(Int player, Int amount) {
    if (!in_range(player)) return false;
    votes[player] = amount;
    return true;
}

// Linux XP2 RVA 0x2c4c250
const Emergency* Manager::DiscussionToEmergency(const Discussion& d) const {
    const auto* def = find_definition(discussion_definitions, d.type);
    if (!def || def->emergency == -1) return nullptr;
    return emergencies.GetEmergency(d.target, def->emergency);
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
    const Int interval = world.turns_between_sessions;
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

// Linux XP2 RVA 0x2c4df90
const Resolution* Manager::FindResolution(Int type) const {
    const auto* def = find_definition(definitions, type);
    const Int id = def ? def->id : -1;
    for (const auto& r : resolutions) if (r.GetResolutionType() == id) return &r;
    return nullptr;
}

// Linux XP2 RVA 0x2c4e260
const Resolution* Manager::FindOldResolution(Int type) const {
    const auto* def = find_definition(definitions, type);
    if (!def || def->id == -1) return nullptr;
    const auto it = history.find(def->id);
    return it == history.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2c4e000
const char* Manager::GetResolutionTypeString(Int type) const {
    const auto* def = find_definition(definitions, type);
    return def ? Resolution(def->id, def->kind).GetResolutionTypeString() : nullptr;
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
bool Discussion::IsNew(Int turn) const {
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

// Linux XP2 RVA 0x2c4d010
bool Manager::SubmitResolutionVotes(Int player, Int resolution, Int requested) {
    if (const auto* d = find_definition(definitions, resolution)) resolution = d->id;
    auto r = std::ranges::find(resolutions, resolution, &Resolution::type);
    if (r == resolutions.end() || !has_player_manager || !players.contains(player)) return false;
    auto& p = players.at(player);
    const Int count = std::min<Hash>(rules.GetMaxVoteswithFavor(p.favor), magnitude(requested));
    if (!r->IsVotingAllowed(segment) || !r->SetPlayerVotes(player, requested < 0 ? -count : count))
        return false;
    p.ChangeDiplomaticFavor(sub(0, rules.GetFavorCostOfVotes(count)), 1);
    return true;
}

// Linux XP2 RVA 0x2c4d1b0
bool Manager::SubmitVotes(Int player, const Discussion& policy, Int requested) {
    auto d = std::ranges::find_if(discussions, [&](auto& item) { return &item == &policy; });
    if (d == discussions.end() || !has_player_manager || !players.contains(player)) return false;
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
    discussions.push_back({target, player, d->id, {d->id}});
    p.ChangeDiplomaticFavor(sub(0, std::min(p.favor, rules.emergency_cost)), 2);
    return true;
}

// Linux XP2 RVA 0x2c4dbc0
const Discussion* Manager::FindDiscussion(Int player, Int target) const {
    for (const auto& d : discussions) if (d.proposer == player && d.target == target) return &d;
    return nullptr;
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
    if (!found) return;
    auto& e = *emergencies.EditEmergency(found->target, found->type);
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
