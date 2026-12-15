#include "Serialization/PlayerCouncilStream.hpp"
#include "Serialization/PlayerID.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/VersionedYieldStream.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;

template<class T>
T read(std::istream& in) {
    T value;
    Read(in, value);
    return value;
}

Id since(std::istream& in, Id version, Id first, Id fallback = 0) {
    return version >= first ? read<Id>(in) : fallback;
}

void write_count(std::ostream& out, std::size_t n) {
    if (n > UINT32_MAX) throw std::length_error("council stream count overflow");
    Write(out, Hash(n));
}

Id index_of(PlayerStream::Definitions rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

std::vector<Id> dense(const std::map<Id, Id>& table) {
    std::vector<Id> values;
    for (auto [key, value] : table) {
        if (Hash(key) != values.size()) throw std::invalid_argument("noncontiguous Congress table");
        values.push_back(value);
    }
    return values;
}

void assign(std::map<Id, Id>& table, const std::vector<Id>& values) {
    table.clear();
    for (Id value : values) table.emplace(Id(table.size()), value);
}

void write_values(std::ostream& out, std::span<const Id> values) {
    write_count(out, values.size());
    for (Id value : values) Write(out, value);
}

void read_slots(std::istream& in, std::span<Id> slots) {
    if (read<Hash>(in) != slots.size()) throw std::invalid_argument("expected 64 influence slots");
    for (auto& value : slots) Read(in, value);
}
} // namespace

// Linux XP2 RVA 0x203c620
Hash CongressStream::ResolutionHash(Hash index) const {
    if (index < resolutions.size()) return resolutions[index];
    return index_of(resolutions, index) < 0 ? none : index;
}

// Linux XP2 RVA 0x203c680
Id CongressStream::ResolutionIndex(Hash key) const {
    return index_of(resolutions, key);
}

// Linux XP2 RVA 0x20356f0
void CongressStream::WriteResolutionHash(std::ostream& out, Hash index) const {
    Write(out, ResolutionHash(index));
}

// Linux XP2 RVA 0x2bf75a0
std::ostream& CongressStream::WriteResolution(std::ostream& out, Id resolution) const {
    WriteResolutionHash(out, Hash(resolution));
    return out;
}

// Linux XP2 RVA 0x2bf75d0
std::istream& CongressStream::ReadResolution(std::istream& in, Id& resolution) const {
    resolution = ResolutionIndex(read<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x2a653e0
std::ostream& CongressStream::WriteRefund(std::ostream& out, const Congress::Refund& refund) const {
    Write(out, Id{12});
    WriteResolution(out, static_cast<Id>(refund.eResolution));
    Write(out, refund.iWhichEffect);
    return Write(out, refund.iRefundPercent);
}

// Linux XP2 RVA 0x2a65430
std::istream& CongressStream::ReadRefund(std::istream& in, Congress::Refund& refund) const {
    read<Id>(in); // Independent version word, no gates.
    Id index;
    ReadResolution(in, index);
    refund.eResolution = GameCore::ResolutionTypes{index};
    Read(in, refund.iWhichEffect);
    return Read(in, refund.iRefundPercent);
}

// Linux XP2 RVA 0x2a69a30
std::ostream& CongressStream::WriteRefunds(std::ostream& out) const {
    write_count(out, council.refunds.size());
    for (const auto& refund : council.refunds) WriteRefund(out, refund);
    return out;
}

// Linux XP2 RVA 0x2a69590
void CongressStream::ReadRefunds(std::istream& in) const {
    council.refunds.clear();
    const auto count = read<Hash>(in);
    for (Hash i = 0; i < count; ++i) ReadRefund(in, council.refunds.emplace_back());
}

// Linux XP2 RVA 0x20e9ec0
Id CongressStream::MinorBonusIndex(Hash key) const {
    return index_of(minor_bonuses, key);
}

// Linux XP2 RVA 0x2a67220
bool CongressStream::WriteMinorBonuses(std::ostream& out, std::span<const Id> values) const {
    if (minor_bonuses.size() != values.size()) throw std::invalid_argument("minor bonus array size mismatch");
    write_count(out, minor_bonuses.size());
    for (std::size_t i = 0; i < minor_bonuses.size(); ++i) {
        Write(out, minor_bonuses[i]);
        Write(out, values[i]);
    }
    return true;
}

// XP2 resize preserves the prefix without initializing newly exposed ints.
// Require the overlay to supply any such values before exposing them to play.
// Linux XP2 RVA 0x2a678a0
bool CongressStream::ReadMinorBonuses(std::istream& in, std::vector<Id>& values) const {
    const auto previous = values.size();
    auto next = values;
    next.resize(minor_bonuses.size());
    std::vector<bool> known(next.size(), false);
    const auto count = read<Hash>(in);
    for (Hash i = 0; i < count; ++i) {
        const auto index = MinorBonusIndex(read<Hash>(in));
        const auto value = read<Id>(in);
        if (index >= 0) {
            next[index] = value;
            known[index] = true;
        }
    }
    for (auto i = previous; i < next.size(); ++i)
        if (!known[i]) throw std::invalid_argument("missing value for new Congress bonus");
    values = std::move(next);
    return true;
}

// Linux XP2 RVA 0x2a67360
bool CongressStream::ReadVersionedBonuses(std::istream& in, std::vector<Id>& values,
                                           Id version, Id first, Id fallback) const {
    if (version >= first) return ReadMinorBonuses(in, values);
    values.assign(minor_bonuses.size(), fallback);
    return true;
}

// Linux XP2 RVA 0x2a65480
std::ostream& CongressStream::WriteCongress(std::ostream& out, const PlayerEffects::Bonuses& bonuses) const {
    Write(out, Id{12});
    Write(out, council.favor);
    Write(out, council.favor_earned);
    Write(out, council.entering_favor);
    Write(out, council.extra_favor);
    Write(out, council.suzerain_multiplier);
    Write(out, council.alliance_multiplier);
    WriteMinorBonuses(out, council.bonus_percent);
    WriteMinorBonuses(out, envoys.favor_by_bonus);
    WriteMinorBonuses(out, dense(routes.by_bonus));
    write_values(out, council.slot_favor);
    WriteMinorBonuses(out, council.trade_route_modifier);
    Write(out, council.emergency_target);
    Write(out, council.emergency_member);
    Write(out, bonuses.great_person_favor);
    Write(out, council.bid_cost_modifier);
    WriteRefunds(out);
    Write(out, council.wants_meeting);
    return Write(out, council.reported_points);
}

// Linux XP2 RVA 0x2a65600
std::istream& CongressStream::ReadCongress(std::istream& in, PlayerEffects::Bonuses& bonuses) const {
    const auto version = read<Id>(in);
    Read(in, council.favor);
    council.favor_earned = since(in, version, 3);
    council.entering_favor = since(in, version, 7);
    Read(in, council.extra_favor);
    Read(in, council.suzerain_multiplier);
    council.alliance_multiplier = since(in, version, 12);
    auto overlay = [&](GameCore::Player::Congress::FavorTable& table, Id first) {
        std::vector<Id> values(table.begin(), table.end());
        ReadVersionedBonuses(in, values, version, first, 0);
        table.clear();
        table.push_back(values.data(), values.size());
    };
    overlay(council.bonus_percent, 4);
    ReadVersionedBonuses(in, envoys.favor_by_bonus, version, 5, 0);
    council.influence_favor.clear();
    council.influence_favor.push_back(envoys.favor_by_bonus.data(), envoys.favor_by_bonus.size());
    auto route_values = dense(routes.by_bonus);
    ReadVersionedBonuses(in, route_values, version, 5, 0);
    assign(routes.by_bonus, route_values);
    council.route_favor.clear();
    council.route_favor.push_back(route_values.data(), route_values.size());
    if (version >= 9) {
        const auto count = read<Hash>(in);
        council.slot_favor.clear();
        for (Hash i = 0; i < count; ++i) council.slot_favor.emplace_back(read<Id>(in));
    }
    overlay(council.trade_route_modifier, 10);
    Read(in, council.emergency_target);
    Read(in, council.emergency_member);
    council.great_person_favor = bonuses.great_person_favor = since(in, version, 8);
    Read(in, council.bid_cost_modifier);
    if (version >= 2) ReadRefunds(in);
    council.wants_meeting = version >= 6 && read<bool>(in);
    council.reported_points = since(in, version, 11);
    return in;
}

// Linux XP2 RVA 0x2b1ed50
std::ostream& InfluenceStream::WriteInfluence(std::ostream& out) const {
    const MessageStream::YieldArrayStream rates{yields};
    const auto& p = envoys.influence;
    const auto& levy = envoys.levy;
    Write(out, Id{22});
    WritePlayerID(out, p.GetPlayer());
    Write(out, p.points_earned_q8);
    Write(out, p.base_points_per_turn_q8);
    Write(out, p.not_earning_points);
    Write(out, p.points_threshold);
    Write(out, p.tokens_per_threshold);
    Write(out, p.tokens_to_give);
    Write(out, p.duplicate_first_tokens);
    Write(out, p.tokens_on_first_to_meet);
    Write(out, p.tokens_on_trade_route_started);
    write_values(out, envoys.received);
    write_values(out, envoys.virtual_tokens);
    write_count(out, envoys.blocked_from.size());
    for (std::size_t i = 0; i < envoys.blocked_from.size(); ++i) Write(out, envoys.blocked_from.test(i));
    rates.WriteYields(out, envoys.yield_per_given_token);
    WritePlayerID(out, levy.suzerain);
    Write(out, envoys.suzerain_changes);
    Write(out, envoys.unique_bonus_disabled);
    Write(out, levy.counter);
    rates.WriteYields(out, envoys.yield_modifier_per_tributary);
    rates.WriteYields(out, envoys.yield_per_tributary);
    write_values(out, envoys.open_borders);
    write_values(out, levy.discounts);
    write_values(out, envoys.copy_luxuries);
    write_values(out, envoys.copy_strategics);
    Write(out, p.duplicate_tokens_when_rival_government);
    Write(out, p.duplicate_tokens_when_trade_route_to);
    Write(out, p.duplicate_tokens_when_same_religion);
    Write(out, levy.capital_sight);
    Write(out, envoys.levy_discount_percent);
    write_values(out, envoys.modifier);
    write_values(out, envoys.maximum);
    return out;
}

// Linux XP2 RVA 0x2b1eff0
std::istream& InfluenceStream::ReadInfluence(std::istream& in, std::optional<Id> expected_owner) const {
    auto& p = envoys.influence;
    auto& levy = envoys.levy;
    const auto version = read<Id>(in);
    Id owner;
    ReadPlayerID(in, owner);
    if (expected_owner && owner != *expected_owner) throw std::invalid_argument("influence owner mismatch");
    envoys.Initialize(owner, Hash(yields.size()), initialize_log);
    auto points = [&] {
        const Id value = read<Id>(in);
        return version >= 3 ? value : Id(Hash(value) << 8);
    };
    p.points_earned_q8 = points();
    p.base_points_per_turn_q8 = points();
    p.not_earning_points = version >= 15 && read<bool>(in);
    Read(in, p.points_threshold);
    Read(in, p.tokens_per_threshold);
    Read(in, p.tokens_to_give);
    Read(in, p.duplicate_first_tokens);
    p.tokens_on_first_to_meet = since(in, version, 20);
    p.tokens_on_trade_route_started = since(in, version, 21);
    read_slots(in, envoys.received);
    if (version >= 16) read_slots(in, envoys.virtual_tokens);
    if (read<Hash>(in) != envoys.blocked_from.size()) throw std::invalid_argument("expected 64 influence flags");
    for (std::size_t i = 0; i < envoys.blocked_from.size(); ++i) envoys.blocked_from.set(i, read<bool>(in));
    MessageStream::YieldArrayStream{yields}.ReadYields(in, envoys.yield_per_given_token);
    if (version >= 2) ReadPlayerID(in, levy.suzerain);
    else levy.suzerain = -1;
    envoys.suzerain_changes = since(in, version, 12);
    envoys.unique_bonus_disabled = since(in, version, 17);
    levy.counter = since(in, version, 2, -1);
    MessageStream::ReadVersionedYields(in, yields, envoys.yield_modifier_per_tributary, version, 4, 0);
    MessageStream::ReadVersionedYields(in, yields, envoys.yield_per_tributary, version, 5, 0);
    if (version >= 6) read_slots(in, envoys.open_borders);
    if (version >= 18) {
        levy.discounts.clear();
        const auto count = read<Hash>(in);
        for (Hash i = 0; i < count; ++i) levy.discounts.push_back(read<Id>(in));
    }
    if (version >= 13) read_slots(in, envoys.copy_luxuries);
    if (version >= 19) read_slots(in, envoys.copy_strategics);
    p.duplicate_tokens_when_rival_government = since(in, version, 7);
    p.duplicate_tokens_when_trade_route_to = since(in, version, 22);
    p.duplicate_tokens_when_same_religion = since(in, version, 10);
    levy.capital_sight = since(in, version, 8, levy.HasSuzerain());
    envoys.levy_discount_percent = since(in, version, 9);
    if (version >= 11) read_slots(in, envoys.modifier);
    if (version >= 14) read_slots(in, envoys.maximum);
    else envoys.maximum = envoys.received;
    return in;
}

} // namespace Simulation::Initialization
