#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "Serialization/PlayerDiplomacyStream.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/City/Culture.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

namespace {
using namespace Simulation;
using namespace Simulation::Diplomacy;
using Stream = Initialization::PlayerDiplomacyStream;
using MessageStream::Write;
namespace init = Initialization;

void check(bool test, const char* message) {
    if (!test) throw std::runtime_error(message);
}

void reject(auto call) {
    try { call(); }
    catch (const std::exception&) { return; }
    throw std::runtime_error("accepted invalid diplomacy stream");
}

std::string bytes(auto... fields) {
    std::ostringstream out;
    (Write(out, fields), ...);
    return out.str();
}

// Each individual operator is checked against a hand-ordered record. A failed
// destination and a truncated final field exercise both error paths.
void record(const std::string& expected, auto write, auto read) {
    std::ostringstream out;
    write(out);
    check(out.str() == expected, "record wire order");
    out.setstate(std::ios::badbit);
    reject([&] { write(out); });
    std::istringstream short_record(expected.substr(0, expected.size() - 1));
    reject([&] { read(short_record); });
    std::istringstream in(expected + "x");
    read(in);
    check(in.get() == 'x', "record alignment");
}

constexpr Id yield_keys[]{101, 102}, unit_keys[]{201, 202}, action_keys[]{301, 302}, source_keys[]{401, 402};
constexpr Id civic_keys[]{501}, tech_keys[]{601}, civilization_keys[]{701};

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Diplomacy player;
    GameCore::Diplomacy::Manager sessions;
    GameCore::Game::DiplomaticRelations relations{2};
    Contact::Manager contacts{game, relations, sessions, 5};
    Deals::Treaties terms{relations};
    Deals::Context context;
    WarContext wars{context};
    ProposalEffects proposals{wars};
    DiplomacyState state{contacts, proposals};
    CityTransfer::World transfers{cities};
    Stream stream{player, yield_keys, unit_keys,
                  action_keys, source_keys, civic_keys, tech_keys, civilization_keys};

    Fixture() {
        game.InitializePlayerManager();
        game.AllocateInstance(0)->game = &game;
        relations.players[0] = &player;
        context.treaties = &terms;
        terms.transfers = &transfers;
        wars.rules[301].index = 0;
        wars.rules[302].index = 1;
        player.player = 0;
        player.state = &state;
        state.unit_count = state.yield_count = 2;
        state.Bind();
        gameplay.Initialize(479);
        PlayerDiploInitParameters init;
        init.serialization = true;
        player.Reset(init);
    }

    void no_draws() const {
        check(gameplay.seed == 479 && !gameplay.calls, "unexpected gameplay RNG");
    }
};

void entries() {
    Fixture f;
    auto& s = f.stream;
    GameCore::Player::DiploVisibilityAddition add{};
    record(bytes(50, -2, 402, 7), [&](auto& out) { s.WriteVisibility(out, {-2, GameCore::DiplomaticVisibilitySources(1), GameCore::DiplomaticSourceTypes(7)}); },
           [&](auto& in) { s.ReadVisibility(in, add); });
    check(add == GameCore::Player::DiploVisibilityAddition{-2, GameCore::DiplomaticVisibilitySources(1), GameCore::DiplomaticSourceTypes(7)}, "dynamic visibility source");
    GameCore::Player::CityWarWeariness loss{};
    record(bytes(0xabcdefffu, -9), [&](auto& out) { s.WriteWeariness(out, {0xabcdefffu, -9}); },
           [&](auto& in) { s.ReadWeariness(in, loss); });
    check(loss.m_cityID == 0xabcdefffu && loss.m_iAmenitiesLost == -9, "city weariness");
    Stream::OldPromise old{};
    record(bytes(46, true, false), [&](auto& out) { s.WriteOldPromise(out, {46, true, false}); },
           [&](auto& in) { s.ReadOldPromise(in, old); });
    check(old.turn == 46 && old.refused && !old.broken, "old promise");
    GameCore::Player::PromiseData data, promise;
    data.turn = 52;
    data.broken = data.reported = true;
    data.broken_turn = 79;
    record(bytes(50, 52, false, true, true, false, 79), [&](auto& out) { s.WritePromise(out, data); },
           [&](auto& in) { s.ReadPromise(in, promise); });
    check(promise.turn == 52 && !promise.refused && promise.broken && promise.reported &&
          !promise.repeated && promise.broken_turn == 79, "promise flags");
    for (auto v : {42, 43, 44}) {
        std::istringstream in(bytes(v, 4, true, false) + std::string(v - 42, 1) + bytes(-1));
        promise.reported = promise.repeated = true;
        s.ReadPromise(in, promise);
        check(promise.reported == (v >= 43) && promise.repeated == (v >= 44) &&
              promise.broken_turn == -1 && in.peek() == EOF, "promise flag versions");
    }
    GameCore::Player::IncursionData item, seen;
    item.turn = -12;
    record(bytes(-12), [&](auto& out) { s.WriteIncursion(out, item); },
           [&](auto& in) { s.ReadIncursion(in, seen); });
    check(seen.turn == -12, "incursion turn");
    Stream::Causes causes{};
    for (unsigned i = 0; i < 9; ++i) {
        Stream::Causes expected{};
        expected[i] = true;
        std::string wire = bytes(50) + std::string(9, 0);
        constexpr unsigned positions[]{1, 4, 2, 3, 0, 5, 6, 7, 8};
        wire[4 + positions[i]] = 1;
        record(wire, [&](auto& out) { s.WriteCauses(out, expected); }, [&](auto& in) { s.ReadCauses(in, causes); });
        check(causes == expected, "casus belli slot order");
    }
    for (int v : {30, 31, 34, 35}) {
        std::istringstream in(bytes(v) + std::string(v < 31 ? 6 : v < 35 ? 7 : 9, 1));
        for (unsigned i = 0; i < 9; ++i) causes[i] = true;
        s.ReadCauses(in, causes);
        check(causes[6] == (v >= 31) && causes[7] == (v >= 35) && causes[8] == (v >= 35) &&
              in.peek() == EOF, "casus belli versions");
    }
    GameCore::Player::MessageData msg{};
    record(bytes(1, false, true, 23, 0xf0000000u),
           [&](auto& out) { s.WriteMessage(out, {false, 23, 0xf0000000u, true}); },
           [&](auto& in) { s.ReadMessage(in, msg); });
    check(msg == GameCore::Player::MessageData{false, 23, 0xf0000000u, true}, "queued message order");
    GameCore::Player::DiplomaticYieldModifier yield{};
    record(bytes(2, 4, 5, 102, -3, true), [&](auto& out) { s.WriteYield(out, {GameCore::DiplomaticYieldSources(4), 5, GameCore::YieldTypes(1), -3, true}); },
           [&](auto& in) { s.ReadYield(in, yield); });
    check(yield == GameCore::Player::DiplomaticYieldModifier{GameCore::DiplomaticYieldSources(4), 5, GameCore::YieldTypes(1), -3, true}, "yield modifier");
    std::istringstream old_yield(bytes(1, 1, 2, 999, 3));
    s.ReadYield(old_yield, yield);
    check(int(yield.m_eYieldType) == -1 && !yield.m_bStackWithOtherDiploYieldModifiers, "unknown yield and missing stack flag");
    GameCore::Player::DiplomaticMovementModifier move{};
    record(bytes(1, 3, 27, -4), [&](auto& out) { s.WriteMovement(out, {GameCore::DiplomaticYieldSources(3), 27, -4}); },
           [&](auto& in) { s.ReadMovement(in, move); });
    check(int(move.m_eSource) == 3 && move.m_iTurnsActive == 27 && move.m_iExtraMoves == -4, "movement modifier");
    GameCore::Player::DiplomaticCombatModifier combat{};
    record(bytes(1, 7, -8, 13, true), [&](auto& out) { s.WriteCombat(out, {GameCore::DiplomaticYieldSources(7), -8, 13, true}); },
           [&](auto& in) { s.ReadCombat(in, combat); });
    check(int(combat.m_eSource) == 7 && combat.m_iTurnsActive == -8 && combat.m_iCombatBonus == 13 && combat.m_bReligiousOnly, "combat modifier");
    GameCore::Player::DiploActionPrereqOverride prereq{};
    record(bytes(1, 302, 501, 601), [&](auto& out) { s.WriteOverride(out, {GameCore::AI::DiplomaticActions(1), GameCore::CivicTypes(0), GameCore::TechTypes(0)}); },
           [&](auto& in) { s.ReadOverride(in, prereq); });
    check(int(prereq.m_eDiploAction) == 1 && !int(prereq.m_eCivicType) && !int(prereq.m_eTechType), "override catalogs");
    Stream::Ban ban{};
    record(bytes(1, 301, 701), [&](auto& out) { s.WriteBan(out, {0, 0}); },
           [&](auto& in) { s.ReadBan(in, ban); });
    check(ban == Stream::Ban{0, 0}, "specific civilization ban");
    record(bytes(1, 302, -1), [&](auto& out) { s.WriteBan(out, {302, 999}); },
           [&](auto& in) { s.ReadBan(in, ban); });
    check(ban == Stream::Ban{1, -1}, "hashed action and unknown civilization");
    Int v = 6;
    s.ClampVisibility(v);
    check(v == 4, "legacy visibility upper bound");
    v = -1;
    s.ClampVisibility(v);
    check(v == -1, "legacy visibility sentinel");
    f.no_draws();
}

void maps() {
    Fixture f;
    Stream::Gossip gossip{{8, 42}, {0xf0000000u, 3}}, reports{{1, 1}, {8, 99}};
    std::pair<Id, Id> report;
    record(bytes(8, 42), [&](auto& out) { Stream::WriteGossipPair(out, *gossip.begin()); },
           [&](auto& in) { Stream::ReadGossipPair(in, report); });
    check(report.first == 8 && report.second == 42, "gossip pair");
    record(bytes(1, 2, 8, 42, 0xf0000000u, 3), [&](auto& out) { Stream::WriteGossip(out, gossip); },
           [&](auto& in) { Stream::ReadGossip(in, reports); });
    check(reports == Stream::Gossip{{1, 1}, {8, 99}, {0xf0000000u, 3}}, "gossip insert retains existing keys");
    Stream::OldPromises old{{7, {22, false, true}}}, prior;
    std::pair<Id, Stream::OldPromise> old_pair;
    const auto legacy = bytes(7, 22, false, true);
    record(legacy, [&](auto& out) { Stream::WriteOldPromisePair(out, *old.begin()); },
           [&](auto& in) { Stream::ReadOldPromisePair(in, old_pair); });
    check(old_pair.first == 7 && old_pair.second.broken, "old promise pair");
    record(bytes(1, 1) + legacy, [&](auto& out) { Stream::WriteOldPromises(out, old); },
           [&](auto& in) { Stream::ReadOldPromises(in, prior); });
    check(prior.at(7).turn == 22, "old promise list");
    Stream::Promises promises, decoded;
    promises[4].refused = true;
    const auto wire = bytes(4, 50, 0, true, false, false, false, -1);
    std::pair<Id, GameCore::Player::PromiseData> promise;
    record(wire, [&](auto& out) { Stream::WritePromisePair(out, *promises.begin()); },
           [&](auto& in) { Stream::ReadPromisePair(in, promise); });
    check(promise.first == 4 && promise.second.refused, "promise pair");
    record(bytes(1, 1) + wire, [&](auto& out) { Stream::WritePromises(out, promises); },
           [&](auto& in) { Stream::ReadPromises(in, decoded); });
    check(decoded.at(4).refused && decoded.at(4).broken_turn == -1, "promise list");
    Stream::Incursions incidents, result;
    incidents[3].emplace_back().turn = 77;
    incidents[3].emplace_back().turn = 5;
    const auto turns = bytes(3, 2, 77, 5);
    std::pair<Id, std::vector<GameCore::Player::IncursionData>> group;
    record(turns, [&](auto& out) { Stream::WriteIncursionPair(out, *incidents.begin()); },
           [&](auto& in) { Stream::ReadIncursionPair(in, group); });
    check(group.first == 3 && group.second.size() == 2 && group.second[0].turn == 77, "incursion pair");
    record(bytes(1, 1) + turns, [&](auto& out) { Stream::WriteIncursions(out, incidents); },
           [&](auto& in) { Stream::ReadIncursions(in, result); });
    check(result.at(3).at(1).turn == 5, "incursion list");
    f.no_draws();
}

void blackboard() {
    Fixture f;
    GameCore::Player::DiplomaticModifierTracker tracker, t;
    tracker.Initialize(-4, -10, -3, 2, 7, 5, "town", -1);
    tracker.active = true;
    tracker.value = -6;
    tracker.elapsed = 11;
    const auto body = bytes(true, -6, -4, -10, -3, 2, 7, 11, 5);
    const auto wire = bytes(13) + body + bytes(4) + "town" + bytes(-1);
    record(wire, [&](auto& out) { Stream::WriteTracker(out, tracker); },
           [&](auto& in) { Stream::ReadTracker(in, t); });
    check(t.active && t.value == -6 && t.initial == -4 && t.maximum == -10 && t.increment == -3 &&
          t.increment_turns == 2 && t.reduction_turns == 7 && t.elapsed == 11 && t.reduction == 5 &&
          t.name == "town" && t.visibility == -1, "tracker fields");
    std::istringstream legacy(bytes(1) + body + bytes(8));
    Stream::ReadTracker(legacy, t);
    check(t.name == "Unknown" && t.visibility == 8, "legacy tracker name");

    GameCore::Player::DiplomacyBlackboard board, decoded;
    board.fixed[-8][0] = -7;
    board.numbers[0x123456789LL][0] = 91;
    board.flags[6][0] = true;
    board.trackers.resize(1);
    board.trackers[0][97] = tracker;
    board.parameter = 21;
    board.parameter_q8 = -58;
    board.scale_q8 = 42;
    board.broken_promises.fill(0);
    int index = 0;
    auto expected = bytes(13, 1, -8, -1, -7) + std::string(252, 0) +
                    bytes(1, 0x23456789, 1, 91) + std::string(252, 0) +
                    bytes(1, 6, 0, true) + std::string(63, 0) + bytes(1, 1, 97) + wire + bytes(21, -58, 42);
    for (auto* row : {&board.one_sided_trade, &board.broken_promise_count, &board.kept_promises,
                      &board.no_promises, &board.first_impressions, &board.broken_promises,
                      &board.broken_pledge_count, &board.kept_pledges, &board.no_pledges}) {
        row->at(63) = ++index;
        expected += std::string(252, 0) + bytes(index);
    }
    record(expected, [&](auto& out) { Stream::WriteBlackboard(out, board); },
           [&](auto& in) { Stream::ReadBlackboard(in, decoded, f.gameplay); });
    check(board.fixed == decoded.fixed && board.numbers == decoded.numbers && board.flags == decoded.flags &&
          decoded.trackers.at(0).at(97).name == "town" && decoded.one_sided_trade[63] == 1 &&
          decoded.broken_promises[63] == 6 && decoded.kept_pledges[63] == 8 && decoded.no_pledges[63] == 9,
          "blackboard records");
    f.no_draws();

    GameCore::Random expected_rng;
    expected_rng.Initialize(479);
    for (int v = 1; v <= 12; ++v) {
        std::string data = bytes(v, 0, 0, 0, 0);
        if (v >= 3) data += bytes(4, -10);
        if (v >= 4) data += bytes(20);
        if (v >= 5 && v <= 8) data += std::string(v == 8 ? 768 : 512, 0);
        if (v >= 5) data += bytes(9) + std::string(252, 0);
        if (v >= 6) data += std::string(256, 0);
        if (v >= 7) data += std::string(512, 0);
        if (v == 11) data += std::string(64, 1);
        if (v == 12) data += bytes(13) + std::string(252, 0);
        if (v >= 10) data += std::string(768, 0);
        GameCore::Player::DiplomacyBlackboard old;
        std::istringstream input(data);
        Stream::ReadBlackboard(input, old, f.gameplay);
        for (auto value : old.first_impressions)
            check(value == expected_rng.Get(100), "legacy first impression");
        check(old.parameter == (v >= 3 ? 4 : -1) && old.scale_q8 == (v >= 4 ? 20 : 256) &&
              old.one_sided_trade[0] == (v >= 5 ? 9 : 0) && old.broken_promises[0] == (v == 12 ? 13 : -1) &&
              f.gameplay.calls == unsigned(64 * v) && f.gameplay.seed == expected_rng.seed && input.peek() == EOF,
              "legacy board alignment and RNG");
    }
}

void diplomacy_body() {
    Fixture f;
    auto& s = f.stream;
    auto& p = f.player;
    auto& occupation = f.transfers.diplomacy[0];
    p.friendly_meeting[2] = p.delegation[3] = p.embassy[4] = true;
    p.open_borders_from[5] = 4;
    p.denounced_turn[1] = 81;
    p.warmonger_modifiers[2] = 55;
    p.weariness[1] = 321;
    p.nukes_used_against[63] = -7;
    occupation.ChangeNumCitiesRazed(1, 5);
    occupation.ChangeNumCitiesLiberated(1, 2);
    occupation.SetNoOccupationPenalties(true);
    occupation.SetOccupyingOriginalCity(2, true);
    p.EditConvertedCities()[4] = true;
    p.EditAllianceTourismMultiplier() = 32;
    p.EditDelegationYields() = {3, 5};
    p.EditEmbassyYields() = {7, 11};
    p.blackboard.trackers[1][22].name = "ally";
    p.EditAllocatedWeariness().push_back({11, 3});
    p.EditAllocatedWeariness().push_back({11, -1});
    p.available_casus_belli[4][7] = true;
    p.AddDiplomaticYieldModifier(2, 4, 1, -9, true);
    p.AddDiplomaticMovementModifier(1, 3, -5);
    p.AddDiplomaticCombatModifier(3, 4, 7, false);
    p.AddDiploActionPrereqOverride(1, 0, -1);
    p.EditCivilizationBans().emplace_back(0, 0);
    for (int i = 1; i < 9; ++i) p.source_turn[i] = i * 10;
    p.grievance_generation_modifier = -7;
    p.grievance_decay_disabled = true;
    p.favor_per_embassy = 13;
    p.EditVisibilityLevels()[1] = GameCore::DiplomaticVisibilityTypes(4);
    p.SetVisibilitySource(1, 1);
    p.AddDynamicVisibility(2, 1, 3);
    p.gossip[2][502] = 7;
    p.messages.push_back({true, 4, 301, false});
    p.promises[1][302].turn = 99;
    p.incursions[1][301].emplace_back().turn = 81;
    p.last_promises[3][302].broken = true;
    p.blocked_entry[0] = true;
    p.alliance_points[2] = 1234;
    p.EditBans() = {7, -8};
    std::ostringstream out;
    s.WriteDiplomacy(out);
    const auto wire = out.str();
    check(wire.starts_with(bytes(50)) && wire[6] && wire[71] && wire[136] &&
          wire.substr(216, 4) == bytes(4) && wire.substr(969, 4) == bytes(5) &&
          wire.substr(1225, 4) == bytes(2) && wire.ends_with(bytes(2, 301, 7, 302, -8)),
          "fixed slots and banned actions");
    check(wire.substr(1985, 4) == bytes(-7), "last opposing player counter");
    p.nukes_used_against[63] = 0;
    const auto turns = wire.find(bytes(20, 30, 10, 40, 50, 80, 60, 70));
    check(turns != std::string::npos, "modifier source turn order");
    const auto visibility = turns + 86;
    p.promises[5][9].turn = -7;
    p.favor = 6;
    auto rerun = [&] {
        std::istringstream in(wire + "x");
        s.ReadDiplomacy(in);
        check(in.get() == 'x' && p.blackboard.player == &p && p.blackboard.trackers.at(1).at(22).name == "ally",
              "component alignment and blackboard owner");
    };
    rerun();
    check(!p.promises.contains(5) && p.promises.at(1).at(302).turn == 99 && p.favor == 6 &&
          p.messages.size() == 1 && p.last_promises.at(3).at(302).broken &&
          p.incursions.at(1).at(301).at(0).turn == 81 && p.GetVisibilitySource(1) == 1 &&
          p.NukesUsedAgainstMe(63) == -7 && p.weariness[1] == 321 && p.warmonger_modifiers[2] == 55 &&
          occupation.GetNumCitiesRazed(1) == 5 && occupation.GetNumCitiesLiberated(1) == 2 &&
          p.HasCityConvertedBy(4) && occupation.IsOccupyingOriginalCity(2) &&
          f.player.AllocatedWeariness().size() == 2 && p.AllianceTourismMultiplier() == 32 &&
          p.favor_per_embassy == 13 && p.CivilizationBans().at(0) == Stream::Ban{0, 0}, "restored live state");
    std::ostringstream replay;
    s.WriteDiplomacy(replay);
    check(replay.str() == wire, "complete diplomacy reserialization");
    const Id reversed_yields[]{102, 101}, changed_units[]{202, 999}, changed_actions[]{302, 301};
    s.yields = reversed_yields;
    s.units = changed_units;
    s.actions = changed_actions;
    rerun();
    check(p.DelegationYields() == std::vector<Int>{5, 3} && p.EmbassyYields() == std::vector<Int>{11, 7} &&
          int(p.YieldModifiers().at(0).m_eYieldType) == 0 && p.blocked_entry.size() == 2 && !p.blocked_entry[0] && !p.blocked_entry[1] &&
          p.Bans() == eastl::vector<Int>{-8, 7} && int(p.CivilizationBans().at(0).m_eDiploAction) == 1 &&
          int(p.ActionOverrides().at(0).m_eDiploAction) == 0, "catalog remapping");
    for (auto pos : {visibility, visibility + 260}) {
        auto invalid = wire;
        invalid.replace(pos, 4, bytes(63));
        std::istringstream input(invalid);
        reject([&] { s.ReadDiplomacy(input); });
    }
    std::istringstream truncated(wire.substr(0, wire.size() - 1));
    reject([&] { s.ReadDiplomacy(truncated); });
    check(p.Bans()[0] == 0 && p.Bans()[1] == 7, "partial action array on truncation");
    p.embassy[8] = true;
    std::istringstream empty;
    reject([&] { s.ReadDiplomacy(empty); });
    check(!p.embassy[8] && p.promises.empty() && f.player.AllocatedWeariness().empty(), "reset before version read");
    s.units = {};
    reject([&] { s.WriteDiplomacy(out); });
    f.no_draws();
}

void versions() {
    Fixture f;
    Stream::LegacyDiscussions discussions{action_keys};
    auto& s = f.stream;
    s.legacy = &discussions;
    const auto& p = f.player;
    for (int v = 1; v <= 50; ++v) {
        std::string data = bytes(v);
        auto zeros = [&](std::size_t n) { data.append(n, 0); };
        zeros(192);
        if (v < 34) {
            data += bytes(true);
            zeros(63);
        } else {
            data += bytes(3);
            zeros(252);
        }
        if (v >= 19) zeros(256);
        if (v >= 7) data += bytes(true);
        zeros(256);
        if (v >= 8) zeros(512);
        if (v >= 18) zeros(256);
        if (v >= 10) zeros(256);
        zeros(128);
        for (int age : {2, 3, 15, 13}) if (v >= age) zeros(256);
        if (v >= 49) data += bytes(1, 101, 42, 0);
        for (int age : {4, 4, 4, 5, 5, 14, 23, 35, 36, 36, 15})
            if (v >= age) data += bytes(age);
        if (v >= 25) data += bytes(true);
        data += bytes(13, 0, 0, 0, 0, -1, 0, 256);
        zeros(9 * 256);
        if (v >= 6) zeros(4);
        if (v >= 17) for (int i = 0; i < 64; ++i) {
            data += bytes(v);
            zeros(v < 31 ? 6 : v < 35 ? 7 : 9);
        }
        for (int age : {20, 22, 27, 28, 38}) if (v >= age) zeros(4);
        for (int age : {20, 20, 20, 21, 26, 33, 26, 30, 24, 24})
            if (v >= age) data += bytes(age);
        if (v >= 32) data += bytes(true);
        if (v >= 48) data += bytes(48);
        if (v >= 45) data += bytes(45);
        if (v >= 46) data += bytes(true);
        if (v >= 37) data += bytes(1, 2, 3, 4, 5, 6, 7);
        if (v >= 50) data += bytes(51, 52);
        data += bytes(64, 6);
        zeros(252);
        data += bytes(64, v < 26 ? 1 : 402, 999);
        zeros(248);
        data += bytes(0, 0);
        if (v >= 16) zeros(4);
        const auto history = [&](bool broken) {
            data += bytes(1, 3, 1, 1, 789);
            if (v >= 41) data += bytes(41);
            data += bytes(54, true, broken);
            if (v >= 41) data += bytes(72);
        };
        if (v >= 9) history(true);
        if (v >= 11) zeros(4);
        if (v >= 12) history(false);
        if (v >= 47) data += bytes(1, 202, true);
        if (v >= 29) data += bytes(1, 6);
        if (v >= 38) data += bytes(1, 302, -9);
        if (v == 39) {
            data += bytes(1, 302);
            zeros(64);
        }
        if (v == 40 || v == 41) {
            data += bytes(1, 301, true);
            zeros(63 * 4);
        }
        std::istringstream in(data + "z");
        s.ReadDiplomacy(in);
        check(in.get() == 'z' && p.open_borders_from[0] == (v >= 34 ? 3 : 1) &&
              p.borders_closed_turn[0] == (v >= 19 ? 0 : -1) &&
              p.DelegationYields()[0] == (v >= 49 ? 42 : 0) &&
              p.GetVisibilityOn(0) == (v >= 10 ? 6 : 4) && p.GetVisibilitySource(0) == 1 &&
              p.GetVisibilitySource(1) == -1 && p.source_turn[8] == (v >= 33 ? 33 : 0) &&
              p.max_warmonger_percent == (v >= 23 ? 23 : 0) && p.warmonger_scaling_q8 == (v >= 15 ? 15 : 0) &&
              p.blocked_entry.at(1) == (v >= 47) && p.favor_per_embassy == (v >= 50 ? 52 : 0) &&
              f.player.Bans()[1] == (v >= 38 ? -9 : 0), "historical diplomacy alignment");
        if (v >= 9) check(p.promises.at(3).at(789).broken_turn == (v < 41 ? 54 : 72), "old broken promise");
        if (v >= 12) check(p.last_promises.at(3).at(789).broken_turn == (v < 41 ? -1 : 72), "old last promise");
        if (v == 40 || v == 41)
            check(discussions.by_player[0].at(0) && !discussions.by_player[1].at(0), "historical discussions");
        f.no_draws();
    }
}

void player_body() {
    Fixture f;
    auto& p = *f.game.GetPlayer(0);
    init::PlayerStream stream{f.config};
    GameCore::Player::Instance::Formations formations(0);
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{formations, goodies, bonuses};
    records.diplomacy_stream = &f.stream;
    using Part = init::PlayerPart;
    std::stringstream wire;
    auto write = [](Part part, std::ostream& out, const auto&) {
        check(part != Part::diplomacy, "diplomacy writer unexpectedly delegated");
        Write(out, part);
        return true;
    };
    f.player.delegation[4] = true;
    stream.WritePlayer(wire, p, records, write);
    f.player.delegation[4] = false;
    stream.ReadPlayer(wire, p, records, [](Part part, std::istream& in, auto&) {
        Part actual;
        MessageStream::Read(in, actual);
        return part == actual && part != Part::diplomacy;
    });
    check(f.player.HasDelegationAt(4) && wire.peek() == EOF, "embedded diplomacy record");
    f.player.player = 1;
    reject([&] { stream.WritePlayer(wire, p, records, write); });
    reject([&] { stream.ReadPlayer(wire, p, records, {}); });
    f.no_draws();
}

// Optional local check. Pass a decompressed canonical save and its matching
// checkpoint-203-owners JSONL. The trace supplies boundaries independently.
void archived(const char* save, const char* trace, const std::filesystem::path& artifacts) {
    std::ifstream file(save, std::ios::binary), owners(trace);
    std::vector<std::string> rows;
    std::vector<std::size_t> tails;
    std::size_t board_end = 0, total = 0;
    for (std::string line; std::getline(owners, line);) {
        if (line.find("\"save\":1,") == std::string::npos) continue;
        const auto offset = [&](std::string_view key) { return std::stoul(line.substr(line.find(key) + key.size())); };
        if (line.find("\"owner\":\"GameCore::Player::DiplomacyBlackboard\"") != std::string::npos)
            board_end = offset("\"end\":");
        if (line.find("\"owner\":\"GameCore::Player::Diplomacy\"") == std::string::npos) continue;
        const auto start = offset("\"start\":"), end = offset("\"end\":");
        check(start < board_end && board_end < end, "nested board boundaries");
        tails.push_back(board_end - start);
        auto& row = rows.emplace_back(end - start, 0);
        file.seekg(start);
        check(bool(file.read(row.data(), row.size())), "short archive");
        total += row.size();
    }
    check(rows.size() == 43 && total == 970209, "unexpected trace");
    auto word = [&](int i, std::size_t offset) {
        Id value;
        std::istringstream in(rows.at(i).substr(offset, 4));
        MessageStream::Read(in, value);
        return value;
    };
    auto catalog = [&](std::size_t offset, Id count, unsigned stride) {
        check(word(0, offset) == count, "archive catalog size");
        std::vector<Id> keys;
        for (Id i = 0; i < count; ++i) keys.push_back(word(0, offset + 4 + i * stride));
        return keys;
    };
    // Catalog order comes from the first player's arrays. For source and
    // civilization references only the encountered hashes are needed.
    const auto yields = catalog(3141, 6, 8), units = catalog(tails[0] + 5054, 116, 5);
    const auto actions = catalog(tails[0] + 5898, 42, 8);
    const Id civs[]{word(0, tails[0] + 888)};
    const Id sources[]{word(0, tails[0] + 1242), word(0, tails[0] + 1246), word(0, tails[0] + 1254),
                       word(0, tails[0] + 1258), word(2, tails[2] + 1218), word(10, tails[10] + 1218)};
    Fixture f;
    auto& s = f.stream;
    s.yields = yields;
    s.units = units;
    s.actions = actions;
    s.visibility_sources = sources;
    s.civilizations = civs;
    f.state.unit_count = units.size();
    f.state.yield_count = yields.size();
    const auto compare = [&](const std::string& data, std::size_t i) {
        std::istringstream in(data);
        s.ReadDiplomacy(in);
        check(in.peek() == EOF, "archived diplomacy end");
        std::ostringstream out;
        s.WriteDiplomacy(out);
        const auto result = out.str();
        if (result != data) {
            const auto diff = std::ranges::mismatch(result, data);
            throw std::runtime_error("archived row " + std::to_string(i) + " differs at " +
                                     std::to_string(diff.in1 - result.begin()));
        }
        f.no_draws();
    };
    for (std::size_t i = 0; i < rows.size(); ++i) {
        compare(rows[i], i);
        if (!i) check(f.player.AllocatedWeariness().size() == 3 && f.player.AllocatedWeariness().at(0).m_iAmenitiesLost == 13 &&
                      f.player.GetVisibilityOn(0) == 2 && f.player.wars_declared == 3 &&
                      f.player.surprise_wars == 1, "first archive state");
    }
    std::cout << "Matched " << rows.size() << " archived diplomacy components (" << total << " bytes)\n";
    if (artifacts.empty()) return;

    // The same catalogs cover these smaller saves. Here the following
    // district header provides a second, independent boundary check.
    const auto granary = artifacts / "linux-granary-growth/native-1/action";
    const auto campus = artifacts / "linux-small-city-campus/frozen-fc3f6b70/source/artifacts/native-small-city-campus-1/action";
    std::set<std::string> distinct;
    std::size_t count = 0;
    total = 0;
    const auto sample = [&](const std::filesystem::path& path, bool major) {
        std::ifstream source(path, std::ios::binary);
        const std::string file_bytes(std::istreambuf_iterator<char>(source), {});
        const auto board = file_bytes.find(bytes(13, 0, 0, 0));
        const auto end = file_bytes.find(bytes(8, 0x10001, 16));
        check(board != std::string::npos && board >= 3290 && end != std::string::npos &&
              end + 3290 - board == (major ? 8564 : 8552), "small archive diplomacy boundaries");
        const auto data = file_bytes.substr(board - 3290, end + 3290 - board);
        compare(data, count++);
        check(f.player.CivilizationBans().size() == std::size_t(major), "archived civilization ban");
        total += data.size();
        distinct.insert(data);
    };
    for (auto owner : {0, 1, 62, 63}) {
        const auto suffix = "-player-" + std::to_string(owner) + "-0.bin";
        for (const auto* name : {"before", "granary-round-1/after", "after"})
            sample(granary / (name + suffix), owner < 2);
        for (const auto* name : {"before", "after", "city-campus-before", "city-campus-selected", "city-campus-completed"})
            sample(campus / (name + suffix), owner < 2);
    }
    check(distinct.size() == 4, "small diplomacy archive diversity");
    std::cout << "Matched " << count << " small diplomacy components (" << total << " bytes, "
              << distinct.size() << " distinct)\n";
}

} // namespace

int main(int argc, char** argv) try {
    entries();
    maps();
    blackboard();
    diplomacy_body();
    versions();
    player_body();
    if (argc == 3 || argc == 4) archived(argv[1], argv[2], argc == 4 ? argv[3] : "");
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
