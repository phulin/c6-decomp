#include "Serialization/PlayerCouncilStream.hpp"
#include "GameCore/Player/Stats.hpp"

#include "GameCore/Unit/Commands/Dismissal.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/VersionedYieldStream.hpp"
#include "ConstructionFixture.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using Ids = std::vector<Id>;
using MessageStream::Write;
using MessageStream::Read;
constexpr Hash bonuses[]{0x87654321, 0xa9012345};
constexpr Hash resolutions[]{0xeedcba99, 0xdeadcafe};
constexpr Hash yields[]{0x90004567, 0x90001234};

void check(bool value, const char* why) {
    if (!value) throw std::runtime_error(why);
}

void reject(auto call) {
    try { call(); }
    catch (const std::invalid_argument&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("expected rejection");
}

void put(std::ostream& out, auto... values) {
    (Write(out, values), ...);
}

struct Fixture {
    GameCore::Player::Congress council;
    GameCore::Player::Influence points;
    DismissalCommands::Player levy;
    Influence::EnvoyPlayer envoys{points, levy, Influence::Kind::major};
    init::CongressStream congress{council, envoys, bonuses, resolutions};
    init::InfluenceStream influence{envoys, yields};
};

void refunds() {
    Fixture f;
    auto& c = f.congress;
    check(c.ResolutionHash(0) == resolutions[0] && c.ResolutionHash(resolutions[1]) == resolutions[1] &&
          c.ResolutionHash(29) == UINT32_MAX && c.ResolutionIndex(0) == 0 &&
          c.ResolutionIndex(resolutions[1]) == 1 && c.ResolutionIndex(29) == -1, "resolution mappings");
    std::stringstream wire;
    c.WriteResolutionHash(wire, 0);
    c.WriteResolution(wire, Id(resolutions[1]));
    c.WriteResolution(wire, -1);
    std::ostringstream expected;
    put(expected, resolutions[0], resolutions[1], UINT32_MAX);
    check(wire.str() == expected.str(), "resolution wire hashes");
    Id resolution;
    for (Id index : {0, 1, -1}) {
        c.ReadResolution(wire, resolution);
        check(resolution == index, "resolution hash remap");
    }
    reject([&] { c.ReadResolution(wire, resolution); });
    std::stringstream row;
    c.WriteRefund(row, {GameCore::ResolutionTypes{1}, INT32_MIN, 150});
    std::stringstream manual;
    put(manual, 12, resolutions[1], INT32_MIN, 150);
    check(row.str() == manual.str(), "refund is versioned separately");
    put(manual, -5, 999u, 13, -30);
    Congress::Refund refund;
    c.ReadRefund(manual, refund);
    check(static_cast<int>(refund.eResolution) == 1 && refund.iWhichEffect == INT32_MIN && refund.iRefundPercent == 150, "refund fields");
    c.ReadRefund(manual, refund);
    check(static_cast<int>(refund.eResolution) == -1 && refund.iWhichEffect == 13 && refund.iRefundPercent == -30, "unknown refund type");
    reject([&] { c.ReadRefund(manual, refund); });
    f.council.refunds = {{GameCore::ResolutionTypes{1}, 2, -5}, {GameCore::ResolutionTypes{0}, 1, 75}};
    std::stringstream list;
    c.WriteRefunds(list);
    check(list.str().size() == 36 && list.str().front() == 2, "counted refund records");
    f.council.refunds.push_back(refund);
    c.ReadRefunds(list);
    check(f.council.refunds.size() == 2 && f.council.refunds[0].iRefundPercent == -5 &&
          f.council.GetResolutionEffectRefundPercent(1, 2) == 0 &&
          f.council.GetResolutionEffectRefundPercent(0, 1) == 75, "refund sequence replaces old state");
    std::istringstream zero(std::string(4, '\0'));
    c.ReadRefunds(zero);
    check(f.council.refunds.empty(), "empty refunds clear existing list");
    std::stringstream bad;
    put(bad, UINT32_MAX);
    reject([&] { c.ReadRefunds(bad); });
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteResolutionHash(bad, 0); });
    reject([&] { c.WriteResolution(bad, 0); });
    reject([&] { c.WriteRefund(bad, refund); });
    reject([&] { c.WriteRefunds(bad); });
}

void tables() {
    Fixture f;
    auto& c = f.congress;
    MessageStream::YieldArrayStream rates{yields};
    check(c.MinorBonusIndex(1) == 1 && c.MinorBonusIndex(bonuses[0]) == 0 &&
          c.MinorBonusIndex(88) == -1, "direct, hashed and unknown minor bonuses");
    Ids values{-3, 7};
    std::stringstream written, expected;
    check(c.WriteMinorBonuses(written, values) && rates.WriteYields(written, values), "write definition tables");
    put(expected, 2, bonuses[0], -3, bonuses[1], 7, 2, yields[0], -3, yields[1], 7);
    check(written.str() == expected.str(), "signed values and hash order");
    reject([&] { c.WriteMinorBonuses(written, {}); });
    reject([&] { rates.WriteYields(written, {}); });
    values.push_back(51);
    std::stringstream wire;
    put(wire, 3, bonuses[1], 21, 98, 32, 1, -17, 3, 0, 14, 999, -1, yields[0], 35);
    check(c.ReadMinorBonuses(wire, values) && values == Ids{-3, -17}, "shrink, keep prefix and last write");
    check(rates.ReadYields(wire, values) && values == Ids{35, -17}, "yield remap, skip and replace");
    check(c.ReadVersionedBonuses(expected, values, 2, 3, 8) && values == Ids{8, 8} &&
          c.ReadVersionedBonuses(expected, values, 3, 3, 8) && values == Ids{-3, 7}, "bonus gate");
    check(MessageStream::ReadVersionedYields(expected, yields, values, 3, 4, -3) && values == Ids{-768, -768} &&
          MessageStream::ReadVersionedYields(expected, yields, values, 4, 4, -3) && values == Ids{-3, 7}, "whole fallback to Q8");
    reject([&] { MessageStream::ReadVersionedYields(expected, yields, {}, 3, 4, 0); });
    reject([&] { rates.ReadYields(expected, values); });
    std::stringstream missing;
    put(missing, 1, bonuses[0], 32);
    Ids growth;
    reject([&] { c.ReadMinorBonuses(missing, growth); });
    reject([&] { c.ReadVersionedBonuses(missing, growth, 4, 4, 0); });
}

std::string congress_wire(Id v) {
    std::ostringstream out;
    put(out, v, -3);
    if (v >= 3) put(out, 4);
    if (v >= 7) put(out, 5);
    put(out, 6, -7);
    if (v >= 12) put(out, 8);
    auto table = [&](Id value) { put(out, 2, bonuses[0], value, bonuses[1], -value); };
    if (v >= 4) table(9);
    if (v >= 5) { table(10); table(11); }
    if (v >= 9) put(out, 3, -4, 5, 12);
    if (v >= 10) table(13);
    put(out, 14, 15);
    if (v >= 8) put(out, 16);
    put(out, 17);
    if (v >= 2) put(out, 1, 12, resolutions[0], -18, 19);
    if (v >= 6) put(out, true);
    if (v >= 11) put(out, 20);
    return out.str();
}

void congress_versions() {
    Fixture f;
    auto& c = f.council;
    c.Initialize(0, true, 2, 1);
    c.last_considered = 33;
    c.completed_turn = 41;
    GameCore::Player::Treasury treasury{0};
    GameCore::Player::Stats stats{treasury, c};
    c.statistics = &stats;
    stats.ChangeDiplomaticVictoryPoints() = ::TrackedValue(true, FixedPointT<8>::FromRaw(777));
    c.report = [](Hash) { throw std::runtime_error("unexpected signal"); };
    for (Id v = 12; v >= 1; --v) {
        c.slot_favor.assign(1, -99);
        c.refunds = {{GameCore::ResolutionTypes{1}, 22, -8}};
        const auto wire = congress_wire(v);
        std::istringstream in(wire + "!");
        f.congress.ReadCongress(in);
        check(in.get() == '!' && c.favor == -3 && c.favor_earned == (v >= 3 ? 4 : 0) &&
              c.entering_favor == (v >= 7 ? 5 : 0) && c.extra_favor == 6 &&
              c.suzerain_multiplier == -7 && c.alliance_multiplier == (v >= 12 ? 8 : 0), "favor versions");
        check(c.GetSuzerainFavorByBonusType(0) == (v >= 4 ? 9 : 0) &&
              f.council.GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes(1)) == (v >= 5 ? -10 : 0) &&
              f.council.GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(1)) == (v >= 5 ? -11 : 0) &&
              c.GetFavorFromGovernmentSlots(0) == (v >= 9 ? -4 : -99) &&
              c.GetSendTradeRouteByBonusTypeModifier(0) == (v >= 10 ? 13 : 0), "bound bonus tables");
        check(c.emergency_target == 14 && c.emergency_member == 15 &&
              f.council.GetGreatPersonFavorModifier() == (v >= 8 ? 16 : 0) && c.bid_cost_modifier == 17 &&
              c.refunds.size() == 1 && c.refunds[0].iRefundPercent == (v >= 2 ? 19 : -8) &&
              c.wants_meeting == (v >= 6) && c.reported_points == (v >= 11 ? 20 : 0), "Congress tail");
        check(c.last_considered == 33 && c.completed_turn == 41 && stats.GetDiplomaticVictoryPoints().Value().raw == 777,
              "unsaved Congress fields");
        if (v == 12) {
            std::ostringstream out;
            f.congress.WriteCongress(out);
            check(out.str() == wire, "current Congress writer");
        }
    }
    f.council.influence_favor.clear();
    std::ostringstream bad;
    reject([&] { f.congress.WriteCongress(bad); });
    const auto bytes = congress_wire(12);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream in(bytes.substr(0, i));
        reject([&] { f.congress.ReadCongress(in); });
    }
}

std::string influence_wire(Id v, Id owner = 0) {
    std::ostringstream out;
    auto slots = [&](Id start) {
        put(out, 64);
        for (Id i = 0; i < 64; ++i) put(out, start + i);
    };
    auto table = [&](Id start) { put(out, 2, yields[0], start, yields[1], -start); };
    put(out, v, owner, -7, 0x1000001);
    if (v >= 15) put(out, true);
    put(out, -1, 2, 3, 4);
    if (v >= 20) put(out, 5);
    if (v >= 21) put(out, 6);
    slots(-60);
    if (v >= 16) slots(8);
    put(out, 64);
    for (Id i = 0; i < 64; ++i) put(out, i == 63 || i == 1);
    table(123);
    if (v >= 2) put(out, 9);
    if (v >= 12) put(out, 10);
    if (v >= 17) put(out, 11);
    if (v >= 2) put(out, 12);
    if (v >= 4) table(13);
    if (v >= 5) table(14);
    if (v >= 6) slots(15);
    if (v >= 18) put(out, 2, 16, -16);
    if (v >= 13) slots(17);
    if (v >= 19) slots(18);
    if (v >= 7) put(out, 19);
    if (v >= 22) put(out, 20);
    if (v >= 10) put(out, 21);
    if (v >= 8) put(out, 22);
    if (v >= 9) put(out, 23);
    if (v >= 11) slots(24);
    if (v >= 14) slots(25);
    return out.str();
}

void influence_versions() {
    Fixture f;
    auto& s = f.influence;
    auto& e = f.envoys;
    auto& p = f.points;
    auto& levy = f.levy;
    Id logs = 0;
    s.initialize_log = [&] {
        ++logs;
        check(!p.initialized && p.owner == 0 && p.points_earned_q8 == 91, "bind before logging and reset");
    };
    p.points_earned_q8 = 91;
    p.giving_tokens_considered = false;
    e.observe = [](const auto&, auto) { throw std::runtime_error("unexpected notification"); };
    for (Id v = 22; v >= 1; --v) {
        e.virtual_tokens[3] = e.open_borders[3] = e.copy_luxuries[3] = e.copy_strategics[3] = e.modifier[3] = 42;
        levy.discounts = {83};
        const auto wire = influence_wire(v);
        std::istringstream in(wire + "!");
        s.ReadInfluence(in);
        check(in.get() == '!' && logs == 1 && p.initialized && !p.giving_tokens_considered && p.owner == 0 &&
              p.points_earned_q8 == (v >= 3 ? -7 : -1792) &&
              p.base_points_per_turn_q8 == (v >= 3 ? 0x1000001 : 256), "signed legacy Q8, parent and cursor");
        check(p.not_earning_points == (v >= 15) && p.points_threshold == -1 && p.tokens_per_threshold == 2 &&
              p.tokens_to_give == 3 && p.duplicate_first_tokens == 4 &&
              p.tokens_on_first_to_meet == (v >= 20 ? 5 : 0) &&
              p.tokens_on_trade_route_started == (v >= 21 ? 6 : 0), "raw award scalars");
        check(e.received[3] == -57 && e.virtual_tokens[3] == (v >= 16 ? 11 : 42) &&
              e.blocked_from.count() == 2 && e.blocked_from[1] && e.blocked_from[63] &&
              e.GetYieldPerGivenToken(1) == -123 && levy.suzerain == (v >= 2 ? 9 : -1) &&
              e.suzerain_changes == (v >= 12 ? 10 : 0) && e.unique_bonus_disabled == (v >= 17 ? 11 : 0) &&
              levy.counter == (v >= 2 ? 12 : -1), "receipt and suzerain records");
        check(e.GetYieldModifierPerTributary(1) == (v >= 4 ? -13 : 0) &&
              e.GetYieldPerTributary(0) == (v >= 5 ? 14 : 0) && e.open_borders[3] == (v >= 6 ? 18 : 42) &&
              levy.discounts == (v >= 18 ? Ids{16, -16} : Ids{83}) &&
              e.copy_luxuries[3] == (v >= 13 ? 20 : 42) && e.copy_strategics[3] == (v >= 19 ? 21 : 42),
              "tribute, levy and copying tables");
        check(p.duplicate_tokens_when_rival_government == (v >= 7 ? 19 : 0) &&
              p.duplicate_tokens_when_trade_route_to == (v >= 22 ? 20 : 0) &&
              p.duplicate_tokens_when_same_religion == (v >= 10 ? 21 : 0) &&
              levy.capital_sight == (v >= 8 ? 22 : Id(v >= 2)) && e.levy_discount_percent == (v >= 9 ? 23 : 0) &&
              e.modifier[3] == (v >= 11 ? 27 : 42) && e.maximum[3] == (v >= 14 ? 28 : -57),
              "token duplication, sight and historical maxima");
        if (v == 22) {
            std::ostringstream out;
            s.WriteInfluence(out);
            check(out.str() == wire, "current Influence writer");
        }
    }
    std::istringstream other(influence_wire(22, 17));
    s.ReadInfluence(other);
    check(logs == 1 && p.owner == 0, "Initialize on a live component keeps its old parent");
    Fixture fresh;
    std::istringstream absent(influence_wire(1, -1));
    fresh.influence.ReadInfluence(absent);
    check(fresh.points.owner == -1 && fresh.envoys.modifier[3] == 0 &&
          fresh.envoys.maximum == fresh.envoys.received, "absent parent, reset omitted arrays");
    std::ostringstream out;
    fresh.influence.WriteInfluence(out);
    check(out.str().substr(4, 4) == std::string(4, '\xff'), "absent parent saved as minus one");
    const auto bytes = influence_wire(22);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream in(bytes.substr(0, i));
        reject([&] { s.ReadInfluence(in); });
    }
    for (auto offset : {41, 561}) {
        auto malformed = bytes;
        malformed.at(offset) = 65;
        std::istringstream in(malformed);
        reject([&] { s.ReadInfluence(in); });
    }
    e.yield_per_given_token.clear();
    reject([&] { s.WriteInfluence(out); });
}

void player_body() {
    Test::ConstructionFixture host;
    host.game.InitializePlayerManager();
    auto& player = *host.game.AllocateInstance(0);
    player.game = &host.game;
    host.gameplay.Initialize(1337);
    host.map_rng.Initialize(21);
    const auto resets = host.gameplay.resets;
    Fixture f;
    f.council.Initialize(0, true, 2, 3);
    f.envoys.Initialize(0, 2);
    f.envoys.congress = &f.council;
    f.council.ChangeDiplomaticFavor(70, 1);
    f.council.ChangeSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes(1), 13);
    f.council.ChangeSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(1), 11);
    f.points.points_earned_q8 = 1025;
    init::PlayerStream stream{host.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses effects{player};
    f.council.ChangGreatPersonFavorModifier(23);
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, effects};
    records.congress_stream = &f.congress;
    records.influence_stream = &f.influence;
    using Part = init::PlayerPart;
    auto writer = [](Part part, std::ostream& out, const auto&) {
        check(part != Part::congress && part != Part::influence, "council component delegated");
        Write(out, part);
        return true;
    };
    auto reader = [&](Part part, std::istream& in, auto&) {
        if (part == Part::cities) check(f.council.favor == 70 && f.points.points_earned_q8 == 0, "before Cities");
        if (part == Part::quests) check(f.points.points_earned_q8 == 1025, "before Quests");
        Part actual;
        Read(in, actual);
        return actual == part && part != Part::congress && part != Part::influence;
    };
    std::stringstream wire;
    stream.WritePlayer(wire, player, records, writer);
    f.council.favor = f.points.points_earned_q8 = f.council.great_person_favor = 0;
    f.council.ResetTables(2, 0);
    f.envoys.Uninitialize();
    stream.ReadPlayer(wire, player, records, reader);
    check(wire.peek() == EOF && f.council.GetSendInfluenceTokenFavorByBonusType(GameCore::MinorCivBonusTypes(1)) == 13 &&
          f.council.GetSendTradeRouteFavorByBonusType(GameCore::MinorCivBonusTypes(1)) == 11 && f.council.GetGreatPersonFavorModifier() == 23 &&
          f.points.initialized && f.points.owner == player.id, "live player, envoy and route bindings");
    f.points.owner = 2;
    reject([&] { stream.WritePlayer(wire, player, records, writer); });
    f.points.owner = 0;
    f.council.id = 5;
    reject([&] { stream.WritePlayer(wire, player, records, writer); });
    f.council.id = 0;
    Fixture other;
    records.influence_stream = &other.influence;
    reject([&] { stream.ReadPlayer(wire, player, records, reader); });
    records.congress_stream = nullptr;
    reject([&] { stream.WritePlayer(wire, player, records, writer); });
    std::istringstream wrong(influence_wire(22, 23));
    reject([&] { other.influence.ReadInfluence(wrong, player.id); });
    check(!other.points.initialized && wrong.tellg() == 8, "reject owner mismatch before initialization");
    check(!host.gameplay.calls && host.gameplay.seed == 1337 && host.gameplay.resets == resets &&
          !host.map_rng.calls && host.map_rng.seed == 21, "player stream consumed RNG");
}

// Test-only owner cuts from the supplied save traces. Both saves share a
// configuration. Use the first player's two definition tables as catalogs.
void archived(const std::filesystem::path& root) {
    std::vector<Hash> minor_rows, yield_rows;
    auto catalog = [](std::istream& in, std::streamoff position, std::vector<Hash>& rows) {
        in.seekg(position);
        Hash count;
        Read(in, count);
        check(count == 6, "archived definition count");
        for (Hash i = 0; i < count; ++i) {
            Read(in, rows.emplace_back());
            Id value;
            Read(in, value);
        }
        in.seekg(0);
    };
    std::size_t total = 0;
    for (std::string kind : {"captured", "benchmark"}) {
        const auto prefix = (root / "linux-save-normalization" / ("trace-" + kind + "-1")).string();
        std::ifstream trace(prefix + ".jsonl"), save(prefix + "-save.bin", std::ios::binary);
        check(trace && save, "missing save trace or original");
        std::string line;
        int pairs = 0;
        unsigned long parent = 0;
        Fixture f;
        while (pairs < 43 && std::getline(trace, line)) {
            if (line.find("\"save\":1,") == line.npos) continue;
            const bool congress = line.find("\"owner\":\"GameCore::Player::Congress\"") != line.npos;
            if (!congress && line.find("\"owner\":\"GameCore::Player::Influence\"") == line.npos) continue;
            auto field = [&](std::string key) {
                const auto pos = line.find(key);
                check(pos != line.npos, "missing trace field");
                return std::stoul(line.substr(pos + key.size()));
            };
            const auto start = field("\"start\":");
            const auto size = field("\"end\":") - start;
            check(size == (congress ? 285 : 2125), "archived component extent");
            save.seekg(start);
            std::string bytes(size, '\0');
            check(bool(save.read(bytes.data(), size)), "short archived component");
            std::istringstream in(bytes);
            std::ostringstream out;
            if (congress) {
                check(!parent, "nested player trace");
                parent = field("\"parent\":");
                if (minor_rows.empty()) catalog(in, 28, minor_rows);
                f.congress.minor_bonuses = minor_rows;
                f.congress.ReadCongress(in);
                f.congress.WriteCongress(out);
                check(f.council.refunds.empty(), "unexpected archived refund");
                if (!pairs) check(f.council.favor == 104 && f.council.favor_earned == 3881, "player zero favor");
            } else {
                check(parent == field("\"parent\":"), "mismatched component trace");
                parent = 0;
                if (yield_rows.empty()) catalog(in, 629, yield_rows);
                f.influence.yields = yield_rows;
                f.envoys.Uninitialize();
                f.influence.ReadInfluence(in, pairs < 41 ? pairs : pairs + 21);
                f.influence.WriteInfluence(out);
                if (!pairs) check(f.points.points_earned_q8 == 27008 && f.points.base_points_per_turn_q8 == 1792,
                                  "player zero influence");
                ++pairs;
            }
            check(in.peek() == EOF && bytes == out.str(), "archived council bytes");
            total += size;
        }
        check(pairs == 43 && !parent, "incomplete trace");
    }
    std::ifstream old(root / "saves" / "xp2-gamecore-stream.bin", std::ios::binary);
    Fixture legacy;
    legacy.congress.minor_bonuses = minor_rows;
    legacy.influence.yields = yield_rows;
    legacy.council.slot_favor.assign(1, -70);
    old.seekg(4670580);
    legacy.congress.ReadCongress(old);
    check(old.tellg() == 4670773 && legacy.council.favor == 104 && legacy.council.favor_earned == 3881 &&
          legacy.council.wants_meeting && !legacy.council.entering_favor &&
          legacy.council.slot_favor.at(0) == -70 && std::ranges::equal(legacy.council.trade_route_modifier, Ids(6, 0)),
          "Congress v6 to Cities boundary");
    old.seekg(5122290);
    legacy.influence.ReadInfluence(old, 0);
    check(old.tellg() == 5124143 && legacy.points.points_earned_q8 == 27008 &&
          legacy.points.base_points_per_turn_q8 == 1792 && legacy.points.points_threshold == 200 &&
          legacy.points.tokens_per_threshold == 3 && legacy.envoys.GetYieldPerGivenToken(2) == 512 &&
          !legacy.points.tokens_on_first_to_meet && !legacy.points.tokens_on_trade_route_started &&
          !legacy.points.duplicate_tokens_when_trade_route_to, "Influence v18 to Quests boundary");
    std::cout << "Checked archived Congress v6 and Influence v18\n";
    std::cout << "Matched 86 Congress and 86 Influence records (" << total << " bytes)\n";
}
} // namespace

int main(int argc, char** argv) {
    refunds();
    tables();
    congress_versions();
    influence_versions();
    player_body();
    if (argc == 2) archived(argv[1]);
}
