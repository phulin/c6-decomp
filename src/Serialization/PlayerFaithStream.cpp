#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Serialization/PlayerFaithStream.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Serialization/PlayerID.hpp"

#include "Serialization/MessageStream.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "Serialization/ResearchStream.hpp"
#include "Serialization/MapResources.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using MessageStream::Read;
using MessageStream::Write;
using Hashes = std::span<const Hash>;
using In = std::istream;
using Out = std::ostream;
constexpr Id religion_version = 20, points_version = 13;

template<class T = Id>
T take(In& in) {
    T value;
    Read(in, value);
    return value;
}

Id index_of(Hashes rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto it = std::ranges::find(rows, key);
    return it == rows.end() ? -1 : Id(it - rows.begin());
}

Hash hash_of(Hashes rows, Id id) {
    if (Hash(id) < rows.size()) return rows[id];
    return index_of(rows, Hash(id)) < 0 ? none : Hash(id);
}

void write_count(Out& out, std::size_t count) {
    if (count > UINT32_MAX) throw std::length_error("player sequence too large");
    Write(out, Hash(count));
}

template<class T, class Decode>
void read_list(In& in, T& rows, Decode decode) {
    const auto count = take<Hash>(in);
    rows.clear();
    for (Hash i = 0; i < count; ++i) decode(rows.emplace_back());
}

void write_array(Out& out, Hashes keys, const auto& values) {
    if (keys.size() != values.size()) throw std::invalid_argument("player array size mismatch");
    write_count(out, keys.size());
    for (std::size_t i = 0; i < keys.size(); ++i) {
        Write(out, keys[i]);
        if constexpr (requires { values[i].raw; }) Write(out, values[i].raw);
        else Write(out, values[i]);
    }
}

void read_array(In& in, Hashes keys, auto& values) {
    for (auto n = take<Hash>(in); n; --n) {
        const auto index = index_of(keys, take<Hash>(in));
        const auto value = take(in);
        if (index >= 0) {
            if (static_cast<std::size_t>(index) >= values.size()) throw std::out_of_range("player array index");
            if constexpr (requires { values[index].raw; }) values[index].raw = value;
            else values[index] = value;
        }
    }
}
} // namespace

// Linux XP2 RVA 0x2d4fb70
Out& WriteYieldType(Out& out, Id type) {
    return Write(out, type);
}

// Linux XP2 RVA 0x2d4fba0
In& ReadYieldType(In& in, Id& type) {
    return Read(in, type);
}

// Linux XP2 RVA 0x2d4fbd0
Out& WriteBeliefYieldType(Out& out, Simulation::Religion::BeliefYieldType type) {
    return Write(out, type);
}

// Linux XP2 RVA 0x2d4fc00
In& ReadBeliefYieldType(In& in, Simulation::Religion::BeliefYieldType& type) {
    return Read(in, type);
}

// Linux XP2 RVA 0x2d4f7a0
Out& PlayerReligionStream::WriteBelief(Out& out, Id belief) const {
    return Write(out, hash_of(beliefs, belief));
}

// Linux XP2 RVA 0x2d4f7d0
In& PlayerReligionStream::ReadBelief(In& in, Id& belief) const {
    belief = index_of(beliefs, take<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x2d4f3b0
Out& PlayerReligionStream::WriteIndividual(Out& out, Id individual) const {
    return Write(out, hash_of(individuals, individual));
}

// Linux XP2 RVA 0x2d4f3e0
In& PlayerReligionStream::ReadIndividual(In& in, Id& individual) const {
    individual = index_of(individuals, take<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x2b5d020
Out& PlayerReligionStream::WriteBeliefYield(Out& out, const Simulation::Religion::BeliefYield& row) const {
    Write(out, religion_version);
    WriteBeliefYieldType(out, row.kind);
    WriteYieldType(out, row.yield);
    Write(out, row.amount);
    Write(out, row.divisor);
    Serialization::WriteIndexToHash(out, row.district, districts);
    return out;
}

// Linux XP2 RVA 0x2b5d080
In& PlayerReligionStream::ReadBeliefYield(In& in, Simulation::Religion::BeliefYield& row) const {
    const auto version = take(in);
    ReadBeliefYieldType(in, row.kind);
    ReadYieldType(in, row.yield);
    Read(in, row.amount);
    Read(in, row.divisor);
    row.district = version >= 5 ? Serialization::ReadHashToIndex(in, districts) : -1;
    return in;
}

// Linux XP2 RVA 0x2b5d100
Out& PlayerReligionStream::WriteWorshipModifier(Out& out, const WorshipModifier& row) {
    Write(out, religion_version);
    WriteYieldType(out, row.yield);
    Write(out, row.percent);
    return Write(out, row.founder_only);
}

// Linux XP2 RVA 0x2b5d150
In& PlayerReligionStream::ReadWorshipModifier(In& in, WorshipModifier& row) {
    take(in);
    ReadYieldType(in, row.yield);
    Read(in, row.percent);
    return Read(in, row.founder_only);
}

// Linux XP2 RVA 0x2b5d1a0
Out& PlayerReligionStream::WriteReligion(Out& out) const {
    const auto values = player.Values();
    const auto& balance = world.players.at(player.id);
    Write(out, religion_version);
    Write(out, balance.faith_q8);
    Write(out, values.faith_rate_change);
    WriteBelief(out, balance.pantheon);
    Write(out, values.beliefs_earned);
    Write(out, values.holy_city);
    write_count(out, values.belief_yields.size());
    for (const auto& row : values.belief_yields) WriteBeliefYield(out, row);
    write_count(out, values.worship_modifiers.size());
    for (const auto& row : values.worship_modifiers) WriteWorshipModifier(out, row);
    Write(out, values.building_discount);
    Write(out, values.spread_distance);
    Write(out, values.combat_loss);
    Write(out, values.launched_inquisition);
    Write(out, values.all_follower_beliefs);
    Write(out, values.majority_founder_belief);
    Write(out, values.faith_per_peaceful_founder);
    Write(out, values.faith_harvest);
    Write(out, values.faith_chop);
    Write(out, values.faith_barbarian_plunder);
    Write(out, values.adopts_ally_religions);
    Write(out, values.ally_capital_as_holy_city);
    Write(out, values.holy_sites_as_holy_cities);
    Write(out, values.spread_modifier);
    Research::Stream::WriteTechnology(out, techs, values.spread_tech);
    Write(out, values.tech_modifier);
    Write(out, values.natural_wonder_relic);
    Write(out, values.dispersal_faith);
    Write(out, values.great_person_pressure);
    Write(out, player.WallAttackCount());
    write_array(out, promotion_classes, player.WallAttackCountsByClass());
    Write(out, values.start_inquisition_charges);
    Write(out, values.trade_destination);
    Write(out, values.trade_origin);
    WriteIndividual(out, values.great_person_founder);
    write_count(out, values.strength_by_religion.size());
    for (Id value : values.strength_by_religion) Write(out, value);
    return out;
}

// Linux XP2 RVA 0x2b5d3d0
In& PlayerReligionStream::ReadReligion(In& in) const {
    auto values = player.Values();
    auto& balance = world.players.at(player.id);
    const auto version = take(in);
    auto field = [&](Id since, Id fallback = 0) { return version >= since ? take(in) : fallback; };
    Read(in, balance.faith_q8);
    Read(in, values.faith_rate_change);
    ReadBelief(in, balance.pantheon);
    Read(in, values.beliefs_earned);
    Read(in, values.holy_city);
    read_list(in, values.belief_yields, [&](auto& row) { ReadBeliefYield(in, row); });
    // Both versioned vectors default to themselves. There is no reset here.
    if (version >= 9)
        read_list(in, values.worship_modifiers, [&](auto& row) { ReadWorshipModifier(in, row); });
    values.building_discount = field(9);
    Read(in, values.spread_distance);
    values.combat_loss = field(11);
    Read(in, values.launched_inquisition);
    values.all_follower_beliefs = version >= 3 && take<bool>(in);
    values.majority_founder_belief = version >= 10 && take<bool>(in);
    values.faith_per_peaceful_founder = field(7);
    values.faith_harvest = field(6);
    values.faith_chop = field(6);
    values.faith_barbarian_plunder = field(6);
    values.adopts_ally_religions = field(2);
    values.ally_capital_as_holy_city = field(2);
    values.holy_sites_as_holy_cities = field(13);
    values.spread_modifier = field(4);
    if (version >= 4) Research::Stream::ReadTechnology(in, techs, values.spread_tech);
    else values.spread_tech = -1;
    values.tech_modifier = field(4);
    values.natural_wonder_relic = field(8);
    values.dispersal_faith = field(12);
    values.great_person_pressure = field(18);
    player.WallAttackCount() = field(19);
    player.WallAttackCountsByClass().resize(promotion_classes.size());
    if (version >= 20) read_array(in, promotion_classes, player.WallAttackCountsByClass());
    else std::ranges::fill(player.WallAttackCountsByClass(), 0);
    values.start_inquisition_charges = field(15, -1);
    values.trade_destination = field(17);
    values.trade_origin = field(17);
    if (version >= 14) ReadIndividual(in, values.great_person_founder);
    else values.great_person_founder = -1;
    if (version >= 16)
        read_list(in, values.strength_by_religion, [&](Id& value) { Read(in, value); });
    return in;
}

// Linux XP2 RVA 0x2d4f340
Out& GreatPeoplePointsStream::WriteClass(Out& out, Id type) const {
    return Write(out, hash_of(classes, type));
}

// Linux XP2 RVA 0x2d4f370
In& GreatPeoplePointsStream::ReadClass(In& in, Id& type) const {
    type = index_of(classes, take<Hash>(in));
    return in;
}

// Linux XP2 RVA 0x2b10b30
Out& GreatPeoplePointsStream::WriteResourceModifier(Out& out, const PlotYield::ResourceModifier& row) const {
    Write(out, points_version);
    WriteYieldType(out, row.yield);
    WriteClass(out, row.person_class);
    WriteResource(out, {definitions}, row.resource);
    return Write(out, row.amount);
}

// Linux XP2 RVA 0x2b10b90
In& GreatPeoplePointsStream::ReadResourceModifier(In& in, PlotYield::ResourceModifier& row) const {
    take(in);
    ReadYieldType(in, row.yield);
    ReadClass(in, row.person_class);
    row.resource = ReadResource(in, {definitions});
    return Read(in, row.amount);
}

// Linux XP2 RVA 0x2b10bf0
Out& GreatPeoplePointsStream::WriteBoost(Out& out, const GreatPeople::GreatPersonEarnedBoost& row) const {
    Write(out, points_version);
    WriteClass(out, row.person_class);
    Write(out, row.tech_boost);
    return Write(out, row.other_players);
}

// Linux XP2 RVA 0x2b10c40
In& GreatPeoplePointsStream::ReadBoost(In& in, GreatPeople::GreatPersonEarnedBoost& row) const {
    const auto version = take(in);
    ReadClass(in, row.person_class);
    Read(in, row.tech_boost);
    row.other_players = version < 11 || take<bool>(in);
    return in;
}

// Linux XP2 RVA 0x2b10cb0
Out& GreatPeoplePointsStream::WritePoints(Out& out) const {
    Write(out, points_version);
    const auto* player = points.GetPlayer();
    WritePlayerID(out, player ? player->id : -1);
    write_array(out, classes, points.totals);
    write_array(out, classes, points.earned);
    write_array(out, classes, points.bonus);
    Write(out, points.free_points);
    Write(out, points.refund_percent);
    Write(out, points.no_faith);
    Write(out, points.no_gold);
    write_array(out, yields, points.patronage_discounts);
    write_array(out, classes, points.bonus_percent);
    write_array(out, yields, points.yield_modifiers);
    write_count(out, points.resource_modifiers.size());
    for (const auto& row : points.resource_modifiers)
        WriteResourceModifier(out, {int(row.m_eYield), int(row.m_eGreatPersonClass), int(row.m_eResource), row.m_iAmount});
    write_count(out, points.earned_boosts.size());
    for (const auto& row : points.earned_boosts) WriteBoost(out, row);
    write_count(out, points.blocked_classes.size());
    for (auto type : points.blocked_classes) WriteClass(out, int(type));
    return out;
}

// Linux XP2 RVA 0x2b10e80
In& GreatPeoplePointsStream::ReadPoints(In& in) const {
    const auto version = take(in);
    Id id;
    ReadPlayerID(in, id);
    if (id < 0 || owner.id != id) throw std::invalid_argument("unresolved Great Person points owner");
    if (classes.size() != points.game.classes.size() || yields.size() != points.game.yield_count)
        throw std::invalid_argument("Great Person points definition count mismatch");
    points.Initialize(owner);
    if (version <= 2) {
        std::vector<Id> whole(classes.size());
        read_array(in, classes, whole);
        if (whole.size() == points.totals.size()) {
            for (std::size_t i = 0; i < whole.size(); ++i)
                points.totals[i].raw = Id(Hash(whole[i]) << 8);
        }
    } else {
        read_array(in, classes, points.totals);
    }
    if (version >= 8) read_array(in, classes, points.earned);
    read_array(in, classes, points.bonus);
    if (version >= 2) Read(in, points.free_points);
    if (version >= 4) Read(in, points.refund_percent);
    if (version >= 9) {
        Read(in, points.no_faith);
        Read(in, points.no_gold);
    }
    if (version >= 5) read_array(in, yields, points.patronage_discounts);
    if (version >= 6) read_array(in, classes, points.bonus_percent);
    if (version >= 7) read_array(in, yields, points.yield_modifiers);
    if (version >= 13) {
        if (owner.plot_player) {
            read_list(in, points.resource_modifiers, [&](auto& row) {
                PlotYield::ResourceModifier value;
                ReadResourceModifier(in, value);
                row.m_eYield = GameCore::YieldTypes(value.yield);
                row.m_eGreatPersonClass = GameCore::GreatPersonClassTypes(value.person_class);
                row.m_eResource = GameCore::ResourceTypes(value.resource);
                row.m_iAmount = value.amount;
            });
        } else if (take<Hash>(in) != 0) {
            throw std::invalid_argument("Great Person resource modifiers require a plot player");
        }
    }
    if (version >= 10) read_list(in, points.earned_boosts, [&](auto& row) { ReadBoost(in, row); });
    if (version >= 12) read_list(in, points.blocked_classes, [&](auto& type) {
        Id value;
        ReadClass(in, value);
        type = GameCore::GreatPersonClassTypes(value);
    });
    return in;
}

} // namespace Simulation::Initialization
