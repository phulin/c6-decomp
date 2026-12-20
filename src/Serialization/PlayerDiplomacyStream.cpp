#include "Serialization/PlayerDiplomacyStream.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/StringStream.hpp"
#include "GameCore/City/Culture.hpp"

#include <algorithm>
#include <bit>
#include <stdexcept>

namespace Simulation::Initialization {
namespace {
using In = std::istream;
using Out = std::ostream;
using Hashes = PlayerDiplomacyStream::Hashes;
using MessageStream::Read;
using MessageStream::Write;
constexpr Id version = 50, board_version = 13;
constexpr unsigned cause_order[]{4, 0, 2, 3, 1, 5, 6, 7, 8};

template<class T = Id>
T take(In& in) {
    T result;
    Read(in, result);
    return result;
}

template<class T>
void since(In& in, Id saved, Id introduced, T& field, T fallback = {}) {
    if (saved >= introduced) Read(in, field);
    else field = fallback;
}

void put(Out& out, const auto&... values) {
    (Write(out, values), ...);
}

void get(In& in, auto&... values) {
    (Read(in, values), ...);
}

void write_slots(Out& out, const auto& slots) {
    for (auto value : slots) Write(out, value);
}

void read_slots(In& in, auto& slots) {
    for (auto& value : slots) Read(in, value);
}

Id index(Hashes rows, Hash key) {
    if (key < rows.size()) return Id(key);
    const auto found = std::ranges::find(rows, key);
    return found == rows.end() ? -1 : Id(found - rows.begin());
}

Hash hash(Hashes rows, Id value) {
    if (Hash(value) < rows.size()) return rows[value];
    return index(rows, Hash(value)) < 0 ? none : Hash(value);
}

void count(Out& out, std::size_t size) {
    if (size > UINT32_MAX) throw std::length_error("diplomacy collection too large");
    Write(out, Hash(size));
}

void write_indexed(Out& out, Hashes keys, const auto& values) {
    if (keys.size() != values.size()) throw std::invalid_argument("diplomacy catalog size mismatch");
    count(out, keys.size());
    for (std::size_t i = 0; i < keys.size(); ++i) put(out, keys[i], values[i]);
}

void read_indexed(In& in, Hashes keys, auto& values) {
    using T = std::remove_cvref_t<decltype(std::as_const(values)[0])>;
    values.assign(keys.size(), T{});
    for (auto n = take<Hash>(in); n; --n) {
        const auto i = index(keys, take<Hash>(in));
        const auto value = take<T>(in);
        if (i >= 0) values[i] = value;
    }
}

void write_list(Out& out, const auto& rows, auto encode) {
    count(out, rows.size());
    for (const auto& row : rows) encode(out, row);
}

void read_list(In& in, auto& rows, auto decode) {
    rows.clear();
    for (auto n = take<Hash>(in); n; --n) decode(in, rows.emplace_back());
}

template<class K, class V>
void write_map(Out& out, const std::map<K, V>& rows, auto encode) {
    count(out, rows.size());
    for (const auto& [key, row] : rows) {
        if constexpr (sizeof(K) == 8) put(out, Hash(key), Hash(std::uint64_t(key) >> 32));
        else Write(out, key);
        encode(out, row);
    }
}

template<class K, class V>
void read_map(In& in, std::map<K, V>& rows, auto decode) {
    rows.clear();
    for (auto n = take<Hash>(in); n; --n) {
        K key;
        if constexpr (sizeof(K) == 8) {
            const std::uint64_t low = take<Hash>(in);
            key = std::bit_cast<K>(low | (std::uint64_t(take<Hash>(in)) << 32));
        } else Read(in, key);
        V row{};
        decode(in, row);
        rows.emplace(key, std::move(row));
    }
}

// The inner vector_maps use insertion into the existing map, including on
// duplicate keys. The outer maps are restored afresh.
template<class V>
In& insert_pairs(In& in, std::map<Hash, V>& rows, auto decode) {
    take(in);
    for (auto n = take<Hash>(in); n; --n) {
        std::pair<Hash, V> row;
        decode(in, row);
        rows.insert(std::move(row));
    }
    return in;
}
} // namespace

// Linux XP2 RVA 0x2a9bca0
Out& PlayerDiplomacyStream::WriteVisibility(Out& out, const GameCore::Player::DiploVisibilityAddition& row) const {
    put(out, version, row.m_iAmount, hash(visibility_sources, int(row.m_eSource)), row.m_eSourceType);
    return out;
}

// Linux XP2 RVA 0x2a9bcf0
In& PlayerDiplomacyStream::ReadVisibility(In& in, GameCore::Player::DiploVisibilityAddition& row) const {
    take(in);
    Read(in, row.m_iAmount);
    row.m_eSource = decltype(row.m_eSource)(index(visibility_sources, take<Hash>(in)));
    return Read(in, row.m_eSourceType);
}

// Linux XP2 RVA 0x2a9bd40
Out& PlayerDiplomacyStream::WriteWeariness(Out& out, const GameCore::Player::CityWarWeariness& row) {
    Write(out, row.m_cityID);
    return Write(out, row.m_iAmenitiesLost);
}

// Linux XP2 RVA 0x2a9bd70
In& PlayerDiplomacyStream::ReadWeariness(In& in, GameCore::Player::CityWarWeariness& row) {
    Read(in, row.m_cityID);
    return Read(in, row.m_iAmenitiesLost);
}

// Linux XP2 RVA 0x2a9bda0
Out& PlayerDiplomacyStream::WriteOldPromise(Out& out, const OldPromise& row) {
    put(out, row.turn, row.refused, row.broken);
    return out;
}

// Linux XP2 RVA 0x2a9bde0
In& PlayerDiplomacyStream::ReadOldPromise(In& in, OldPromise& row) {
    get(in, row.turn, row.refused, row.broken);
    return in;
}

// Linux XP2 RVA 0x2a9be20
Out& PlayerDiplomacyStream::WritePromise(Out& out, const GameCore::Player::PromiseData& row) {
    put(out, version, row.turn, row.refused, row.broken, row.reported, row.repeated, row.broken_turn);
    return out;
}

// Linux XP2 RVA 0x2a9be90
In& PlayerDiplomacyStream::ReadPromise(In& in, GameCore::Player::PromiseData& row) {
    const auto saved = take(in);
    get(in, row.turn, row.refused, row.broken);
    since(in, saved, 43, row.reported);
    since(in, saved, 44, row.repeated);
    return Read(in, row.broken_turn);
}

// Linux XP2 RVA 0x2a9bf40
Out& PlayerDiplomacyStream::WriteIncursion(Out& out, const GameCore::Player::IncursionData& row) {
    return Write(out, row.turn);
}

// Linux XP2 RVA 0x2a9bf50
In& PlayerDiplomacyStream::ReadIncursion(In& in, GameCore::Player::IncursionData& row) {
    return Read(in, row.turn);
}

// Linux XP2 RVA 0x2a9bf60
Out& PlayerDiplomacyStream::WriteCauses(Out& out, const Causes& row) {
    Write(out, version);
    for (auto i : cause_order) Write(out, row[i]);
    return out;
}

// Linux XP2 RVA 0x2a9bff0
In& PlayerDiplomacyStream::ReadCauses(In& in, Causes& row) {
    const auto saved = take(in);
    for (auto i : cause_order) {
        if (i < 6) Read(in, row[i]);
        else since(in, saved, i == 6 ? 31 : 35, row[i]);
    }
    return in;
}

// Linux XP2 RVA 0x2a9c0e0
Out& PlayerDiplomacyStream::WriteMessage(Out& out, const GameCore::Player::MessageData& row) {
    put(out, 1, row.m_isKudo, row.m_isHiddenAgenda, row.m_recipient, row.m_messageHash);
    return out;
}

// Linux XP2 RVA 0x2a9c140
In& PlayerDiplomacyStream::ReadMessage(In& in, GameCore::Player::MessageData& row) {
    take(in);
    get(in, row.m_isKudo, row.m_isHiddenAgenda, row.m_recipient, row.m_messageHash);
    return in;
}

// Linux XP2 RVA 0x2a9c1a0
Out& PlayerDiplomacyStream::WriteYield(Out& out, const GameCore::Player::DiplomaticYieldModifier& row) const {
    put(out, 2, row.m_eSource, row.m_iTurnsActive, hash(yields, int(row.m_eYieldType)), row.m_iYieldModifier, row.m_bStackWithOtherDiploYieldModifiers);
    return out;
}

// Linux XP2 RVA 0x2a9c210
In& PlayerDiplomacyStream::ReadYield(In& in, GameCore::Player::DiplomaticYieldModifier& row) const {
    const auto saved = take(in);
    get(in, row.m_eSource, row.m_iTurnsActive);
    row.m_eYieldType = decltype(row.m_eYieldType)(index(yields, take<Hash>(in)));
    Read(in, row.m_iYieldModifier);
    since(in, saved, 2, row.m_bStackWithOtherDiploYieldModifiers);
    return in;
}

// Linux XP2 RVA 0x2a9c290
Out& PlayerDiplomacyStream::WriteMovement(Out& out, const GameCore::Player::DiplomaticMovementModifier& row) {
    put(out, 1, row.m_eSource, row.m_iTurnsActive, row.m_iExtraMoves);
    return out;
}

// Linux XP2 RVA 0x2a9c2e0
In& PlayerDiplomacyStream::ReadMovement(In& in, GameCore::Player::DiplomaticMovementModifier& row) {
    take(in);
    get(in, row.m_eSource, row.m_iTurnsActive, row.m_iExtraMoves);
    return in;
}

// Linux XP2 RVA 0x2a9c330
Out& PlayerDiplomacyStream::WriteCombat(Out& out, const GameCore::Player::DiplomaticCombatModifier& row) {
    put(out, 1, row.m_eSource, row.m_iTurnsActive, row.m_iCombatBonus, row.m_bReligiousOnly);
    return out;
}

// Linux XP2 RVA 0x2a9c390
In& PlayerDiplomacyStream::ReadCombat(In& in, GameCore::Player::DiplomaticCombatModifier& row) {
    take(in);
    get(in, row.m_eSource, row.m_iTurnsActive, row.m_iCombatBonus, row.m_bReligiousOnly);
    return in;
}

// Linux XP2 RVA 0x2a9c3f0
Out& PlayerDiplomacyStream::WriteOverride(Out& out, const GameCore::Player::DiploActionPrereqOverride& row) const {
    put(out, 1, hash(actions, int(row.m_eDiploAction)), hash(civics, int(row.m_eCivicType)), hash(technologies, int(row.m_eTechType)));
    return out;
}

// Linux XP2 RVA 0x2a9c440
In& PlayerDiplomacyStream::ReadOverride(In& in, GameCore::Player::DiploActionPrereqOverride& row) const {
    take(in);
    row.m_eDiploAction = decltype(row.m_eDiploAction)(index(actions, take<Hash>(in)));
    row.m_eCivicType = decltype(row.m_eCivicType)(index(civics, take<Hash>(in)));
    row.m_eTechType = decltype(row.m_eTechType)(index(technologies, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2a9c490
Out& PlayerDiplomacyStream::WriteBan(Out& out, const Ban& row) const {
    put(out, 1, hash(actions, int(row.m_eDiploAction)), hash(civilizations, int(row.m_eCivilization)));
    return out;
}

// Linux XP2 RVA 0x2a9c4e0
In& PlayerDiplomacyStream::ReadBan(In& in, Ban& row) const {
    take(in);
    row.m_eDiploAction = decltype(row.m_eDiploAction)(index(actions, take<Hash>(in)));
    row.m_eCivilization = decltype(row.m_eCivilization)(index(civilizations, take<Hash>(in)));
    return in;
}

// Linux XP2 RVA 0x2a9e540
Out& PlayerDiplomacyStream::WriteGossipPair(Out& out, const Gossip::value_type& row) {
    Write(out, row.first);
    Write(out, row.second);
    return out;
}

// Linux XP2 RVA 0x2a9e570
In& PlayerDiplomacyStream::ReadGossipPair(In& in, std::pair<Hash, Gossip::mapped_type>& row) {
    Read(in, row.first);
    Read(in, row.second);
    return in;
}

// Linux XP2 RVA 0x2a9e5a0
Out& PlayerDiplomacyStream::WriteGossip(Out& out, const Gossip& rows) {
    Write(out, 1);
    write_list(out, rows, WriteGossipPair);
    return out;
}

// Linux XP2 RVA 0x2a9e620
In& PlayerDiplomacyStream::ReadGossip(In& in, Gossip& rows) {
    return insert_pairs(in, rows, ReadGossipPair);
}

// Linux XP2 RVA 0x2a9e6a0
Out& PlayerDiplomacyStream::WriteOldPromisePair(Out& out, const OldPromises::value_type& row) {
    Write(out, row.first);
    WriteOldPromise(out, row.second);
    return out;
}

// Linux XP2 RVA 0x2a9e6d0
In& PlayerDiplomacyStream::ReadOldPromisePair(In& in, std::pair<Hash, OldPromises::mapped_type>& row) {
    Read(in, row.first);
    ReadOldPromise(in, row.second);
    return in;
}

// Linux XP2 RVA 0x2a9e700
Out& PlayerDiplomacyStream::WriteOldPromises(Out& out, const OldPromises& rows) {
    Write(out, 1);
    write_list(out, rows, WriteOldPromisePair);
    return out;
}

// Linux XP2 RVA 0x2a9e780
In& PlayerDiplomacyStream::ReadOldPromises(In& in, OldPromises& rows) {
    return insert_pairs(in, rows, ReadOldPromisePair);
}

// Linux XP2 RVA 0x2a9e800
Out& PlayerDiplomacyStream::WritePromisePair(Out& out, const Promises::value_type& row) {
    Write(out, row.first);
    WritePromise(out, row.second);
    return out;
}

// Linux XP2 RVA 0x2a9e830
In& PlayerDiplomacyStream::ReadPromisePair(In& in, std::pair<Hash, Promises::mapped_type>& row) {
    Read(in, row.first);
    ReadPromise(in, row.second);
    return in;
}

// Linux XP2 RVA 0x2a9e860
Out& PlayerDiplomacyStream::WritePromises(Out& out, const Promises& rows) {
    Write(out, 1);
    write_list(out, rows, WritePromisePair);
    return out;
}

// Linux XP2 RVA 0x2a9e8e0
In& PlayerDiplomacyStream::ReadPromises(In& in, Promises& rows) {
    return insert_pairs(in, rows, ReadPromisePair);
}

// Linux XP2 RVA 0x2a9e960
Out& PlayerDiplomacyStream::WriteIncursionPair(Out& out, const Incursions::value_type& row) {
    Write(out, row.first);
    write_list(out, row.second, WriteIncursion);
    return out;
}

// Linux XP2 RVA 0x2a9e990
In& PlayerDiplomacyStream::ReadIncursionPair(In& in, std::pair<Hash, Incursions::mapped_type>& row) {
    Read(in, row.first);
    read_list(in, row.second, ReadIncursion);
    return in;
}

// Linux XP2 RVA 0x2a9e9c0
Out& PlayerDiplomacyStream::WriteIncursions(Out& out, const Incursions& rows) {
    Write(out, 1);
    write_list(out, rows, WriteIncursionPair);
    return out;
}

// Linux XP2 RVA 0x2a9ea40
In& PlayerDiplomacyStream::ReadIncursions(In& in, Incursions& rows) {
    return insert_pairs(in, rows, ReadIncursionPair);
}

// Linux XP2 RVA 0x2ada7c0
Out& PlayerDiplomacyStream::WriteTracker(Out& out, const GameCore::Player::DiplomaticModifierTracker& t) {
    put(out, board_version, t.active, t.value, t.initial, t.maximum, t.increment,
        t.increment_turns, t.reduction_turns, t.elapsed, t.reduction);
    MessageStream::WriteString(out, t.name);
    return Write(out, t.visibility);
}

// Linux XP2 RVA 0x2ada870
In& PlayerDiplomacyStream::ReadTracker(In& in, GameCore::Player::DiplomaticModifierTracker& t) {
    const auto saved = take(in);
    get(in, t.active, t.value, t.initial, t.maximum, t.increment,
        t.increment_turns, t.reduction_turns, t.elapsed, t.reduction);
    if (saved >= 2) MessageStream::ReadString(in, t.name);
    else t.name = "Unknown";
    return Read(in, t.visibility);
}

// Linux XP2 RVA 0x2ada390
Out& PlayerDiplomacyStream::WriteBlackboard(Out& out, const GameCore::Player::DiplomacyBlackboard& board) {
    Write(out, board_version);
    auto slots = [](Out& stream, const auto& row) { write_slots(stream, row); };
    write_map(out, board.fixed, slots);
    write_map(out, board.numbers, slots);
    write_map(out, board.flags, slots);
    write_list(out, board.trackers, [](Out& stream, const auto& row) { write_map(stream, row, WriteTracker); });
    put(out, board.parameter, board.parameter_q8, board.scale_q8);
    write_slots(out, board.one_sided_trade);
    write_slots(out, board.broken_promise_count);
    write_slots(out, board.kept_promises);
    write_slots(out, board.no_promises);
    write_slots(out, board.first_impressions);
    write_slots(out, board.broken_promises);
    write_slots(out, board.broken_pledge_count);
    write_slots(out, board.kept_pledges);
    write_slots(out, board.no_pledges);
    return out;
}

// Linux XP2 RVA 0x2ada4a0
In& PlayerDiplomacyStream::ReadBlackboard(In& in, GameCore::Player::DiplomacyBlackboard& board, GameCore::Random& gameplay) {
    const auto saved = take(in);
    auto slots = [](In& stream, auto& row) { read_slots(stream, row); };
    read_map(in, board.fixed, slots);
    read_map(in, board.numbers, slots);
    read_map(in, board.flags, slots);
    read_list(in, board.trackers, [](In& stream, auto& row) { read_map(stream, row, ReadTracker); });
    since(in, saved, 3, board.parameter, -1);
    since(in, saved, 3, board.parameter_q8);
    since(in, saved, 4, board.scale_q8, 256);
    if (saved < 9) {
        std::array<Id, 64> obsolete;
        if (saved >= 5) {
            read_slots(in, obsolete);
            read_slots(in, obsolete);
        }
        if (saved >= 8) read_slots(in, obsolete);
    }
    if (saved >= 5) read_slots(in, board.one_sided_trade);
    if (saved >= 6) read_slots(in, board.broken_promise_count);
    if (saved >= 7) {
        read_slots(in, board.kept_promises);
        read_slots(in, board.no_promises);
    }
    if (saved >= 13) read_slots(in, board.first_impressions);
    else for (auto& value : board.first_impressions) value = gameplay.Get(100);
    if (saved >= 12) read_slots(in, board.broken_promises);
    else if (saved == 11) {
        std::array<bool, 64> obsolete;
        read_slots(in, obsolete);
    }
    if (saved >= 10) {
        read_slots(in, board.broken_pledge_count);
        read_slots(in, board.kept_pledges);
        read_slots(in, board.no_pledges);
    }
    return in;
}

namespace {
// Source turns use the same source indices as the live yield, combat and
// movement modifiers. Their wire order follows the declaration history.
constexpr unsigned sources[]{2, 3, 1, 4, 5, 8, 6, 7};
constexpr Id source_versions[]{20, 20, 20, 21, 26, 33, 26, 30};

void read_history(In& in, Id saved, std::map<Id, PlayerDiplomacyStream::Promises>& target) {
    if (saved >= 41) {
        read_map(in, target, PlayerDiplomacyStream::ReadPromises);
        return;
    }
    std::map<Id, PlayerDiplomacyStream::OldPromises> old;
    read_map(in, old, PlayerDiplomacyStream::ReadOldPromises);
    for (const auto& [other, rows] : old) {
        for (const auto& [type, row] : rows) {
            auto& promise = target[other][type];
            promise.turn = row.turn;
            promise.refused = row.refused;
            promise.broken = row.broken;
            promise.reported = promise.repeated = false;
            promise.broken_turn = row.broken ? row.turn : -1;
        }
    }
}
} // namespace

// Linux XP2 RVA 0x2a9c520
Out& PlayerDiplomacyStream::WriteDiplomacy(Out& out) const {
    const auto& p = player;
    if (!p.state) throw std::invalid_argument("diplomacy requires initialized player state");
    Write(out, version);
    write_slots(out, p.friendly_meeting);
    write_slots(out, p.delegation);
    write_slots(out, p.embassy);
    write_slots(out, p.open_borders_from);
    write_slots(out, p.borders_closed_turn);
    Write(out, p.enforce_borders);
    write_slots(out, p.denounced_turn);
    write_slots(out, p.CitiesRazed());
    write_slots(out, p.CitiesLiberated());
    write_slots(out, p.tiles_culture_bombed);
    write_slots(out, p.nukes_used_against);
    write_slots(out, p.ConvertedCities());
    write_slots(out, p.OccupiedCities());
    write_slots(out, p.last_deal_turn);
    write_slots(out, p.weariness);
    write_slots(out, p.warmonger_modifiers);
    write_slots(out, p.met_era);
    write_indexed(out, yields, p.DelegationYields());
    write_indexed(out, yields, p.EmbassyYields());
    put(out, p.enemy_weariness, p.domestic_weariness, p.overall_weariness, p.joint_experience_range,
        p.joint_plunder_multiplier, p.allied_war_discount, p.max_warmonger_percent, p.alliance_modifier,
        p.trade_modifier, p.common_enemy_modifier, p.warmonger_scaling_q8, p.NoOccupationPenalties());
    WriteBlackboard(out, p.blackboard);
    write_list(out, p.AllocatedWeariness(), WriteWeariness);
    for (const auto& row : p.available_casus_belli) WriteCauses(out, row);
    write_list(out, p.YieldModifiers(), [this](Out& s, const auto& row) { WriteYield(s, row); });
    write_list(out, p.MovementModifiers(), WriteMovement);
    write_list(out, p.CombatModifiers(), WriteCombat);
    write_list(out, p.ActionOverrides(), [this](Out& s, const auto& row) { WriteOverride(s, row); });
    write_list(out, p.CivilizationBans(), [this](Out& s, const auto& row) { WriteBan(s, row); });
    for (const auto source : sources) Write(out, p.source_turn[source]);
    put(out, p.wars_declared, p.surprise_wars, p.shared_visibility, p.grievance_generation_modifier,
        p.grievance_decay_modifier, p.grievance_decay_disabled, p.alliance_science, p.AllianceTourismMultiplier(),
        p.alliance_culture, p.alliance_faith, p.alliance_pressure, p.alliance_envoys, p.alliance_research_turns,
        p.favor_per_delegation, p.favor_per_embassy);
    count(out, p.VisibilityLevels().size());
    write_slots(out, p.VisibilityLevels());
    count(out, p.VisibilitySources().size());
    for (auto source : p.VisibilitySources()) Write(out, hash(visibility_sources, int(source)));
    write_list(out, p.DynamicBonuses(), [this](Out& s, const auto& row) { WriteVisibility(s, row); });
    write_map(out, p.gossip, WriteGossip);
    write_list(out, p.messages, WriteMessage);
    write_map(out, p.promises, WritePromises);
    write_map(out, p.incursions, WriteIncursions);
    write_map(out, p.last_promises, WritePromises);
    write_indexed(out, units, p.blocked_entry);
    count(out, p.alliance_points.size());
    write_slots(out, p.alliance_points);
    write_indexed(out, actions, p.Bans());
    return out;
}

// Linux XP2 RVA 0x2ab16c0
void PlayerDiplomacyStream::ClampVisibility(Id& value) {
    value = std::min(value, 4);
}

// Linux XP2 RVA 0x2a9c9b0
In& PlayerDiplomacyStream::ReadDiplomacy(In& in) const {
    auto& p = player;
    if (!p.state) throw std::invalid_argument("diplomacy requires initialized player state");
    Diplomacy::PlayerDiploInitParameters init;
    init.serialization = true;
    p.Reset(init);
    const auto saved = take(in);
    read_slots(in, p.friendly_meeting);
    read_slots(in, p.delegation);
    read_slots(in, p.embassy);
    if (saved >= 34) read_slots(in, p.open_borders_from);
    else {
        std::array<bool, 64> open;
        read_slots(in, open);
        std::ranges::copy(open, p.open_borders_from.begin());
    }
    if (saved >= 19) read_slots(in, p.borders_closed_turn);
    since(in, saved, 7, p.enforce_borders);
    read_slots(in, p.denounced_turn);
    if (saved >= 8) {
        read_slots(in, p.EditCitiesRazed());
        read_slots(in, p.EditCitiesLiberated());
    }
    if (saved >= 18) read_slots(in, p.tiles_culture_bombed);
    if (saved >= 10) read_slots(in, p.nukes_used_against);
    read_slots(in, p.EditConvertedCities());
    read_slots(in, p.EditOccupiedCities());
    if (saved >= 2) read_slots(in, p.last_deal_turn);
    if (saved >= 3) read_slots(in, p.weariness);
    if (saved >= 15) read_slots(in, p.warmonger_modifiers);
    if (saved >= 13) read_slots(in, p.met_era);
    if (saved >= 49) {
        read_indexed(in, yields, p.EditDelegationYields());
        read_indexed(in, yields, p.EditEmbassyYields());
    }
    since(in, saved, 4, p.enemy_weariness);
    since(in, saved, 4, p.domestic_weariness);
    since(in, saved, 4, p.overall_weariness);
    since(in, saved, 5, p.joint_experience_range);
    since(in, saved, 5, p.joint_plunder_multiplier);
    since(in, saved, 14, p.allied_war_discount);
    since(in, saved, 23, p.max_warmonger_percent);
    since(in, saved, 35, p.alliance_modifier);
    since(in, saved, 36, p.trade_modifier);
    since(in, saved, 36, p.common_enemy_modifier);
    since(in, saved, 15, p.warmonger_scaling_q8);
    since(in, saved, 25, p.EditNoOccupationPenalties());
    ReadBlackboard(in, p.blackboard, p.state->contacts.game.gameplay);
    if (saved >= 6) read_list(in, p.EditAllocatedWeariness(), ReadWeariness);
    if (saved >= 17) for (auto& row : p.available_casus_belli) ReadCauses(in, row);
    if (saved >= 20)
        read_list(in, p.EditYieldModifiers(), [this](In& s, auto& row) { ReadYield(s, row); });
    if (saved >= 22) read_list(in, p.EditMovementModifiers(), ReadMovement);
    if (saved >= 27) read_list(in, p.EditCombatModifiers(), ReadCombat);
    if (saved >= 28)
        read_list(in, p.EditActionOverrides(), [this](In& s, auto& row) { ReadOverride(s, row); });
    if (saved >= 38) read_list(in, p.EditCivilizationBans(), [this](In& s, auto& row) { ReadBan(s, row); });
    for (std::size_t i = 0; i < std::size(sources); ++i)
        since(in, saved, source_versions[i], p.source_turn[sources[i]]);
    since(in, saved, 24, p.wars_declared);
    since(in, saved, 24, p.surprise_wars);
    since(in, saved, 32, p.shared_visibility);
    since(in, saved, 48, p.grievance_generation_modifier);
    since(in, saved, 45, p.grievance_decay_modifier);
    since(in, saved, 46, p.grievance_decay_disabled);
    since(in, saved, 37, p.alliance_science);
    since(in, saved, 37, p.EditAllianceTourismMultiplier());
    since(in, saved, 37, p.alliance_culture);
    since(in, saved, 37, p.alliance_faith);
    since(in, saved, 37, p.alliance_pressure);
    since(in, saved, 37, p.alliance_envoys);
    since(in, saved, 37, p.alliance_research_turns);
    since(in, saved, 50, p.favor_per_delegation);
    since(in, saved, 50, p.favor_per_embassy);
    if (take<Hash>(in) != p.VisibilityLevels().size()) throw std::invalid_argument("invalid visibility size");
    read_slots(in, p.EditVisibilityLevels());
    if (take<Hash>(in) != p.VisibilitySources().size())
        throw std::invalid_argument("invalid visibility source size");
    if (saved >= 26) {
        for (auto& source : p.EditVisibilitySources()) source = GameCore::DiplomaticVisibilitySources(index(visibility_sources, take<Hash>(in)));
    } else {
        std::array<Id, 64> previous;
        read_slots(in, previous);
        for (std::size_t i = 0; i < previous.size(); ++i)
            if (previous[i] < Id(visibility_sources.size())) p.EditVisibilitySources()[i] = GameCore::DiplomaticVisibilitySources(previous[i]);
    }
    read_list(in, p.EditDynamicBonuses(), [this](In& s, auto& row) { ReadVisibility(s, row); });
    read_map(in, p.gossip, ReadGossip);
    if (saved >= 16) read_list(in, p.messages, ReadMessage);
    if (saved >= 9) read_history(in, saved, p.promises);
    if (saved >= 11) read_map(in, p.incursions, ReadIncursions);
    if (saved >= 12) read_history(in, saved, p.last_promises);
    if (saved >= 47) read_indexed(in, units, p.blocked_entry);
    if (saved >= 29) read_list(in, p.alliance_points, [](In& s, Id& value) { Read(s, value); });
    p.EditBans().resize(actions.size());
    if (saved >= 38) read_indexed(in, actions, p.EditBans());
    if (saved == 39) {
        for (auto n = take<Hash>(in); n; --n) {
            take<Hash>(in);
            std::array<bool, 64> obsolete;
            read_slots(in, obsolete);
        }
    } else if (saved == 40 || saved == 41) {
        if (!legacy) throw std::logic_error("missing historical discussion list");
        for (auto& row : legacy->by_player) read_indexed(in, legacy->types, row);
    }
    if (saved < 10) for (auto& value : p.EditVisibilityLevels()) {
        Id level = int(value);
        ClampVisibility(level);
        value = GameCore::DiplomaticVisibilityTypes(level);
    }
    return in;
}

} // namespace Simulation::Initialization
