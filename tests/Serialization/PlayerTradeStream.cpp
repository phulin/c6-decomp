#include "PlayerArchiveFixture.hpp"
#include "Serialization/PlayerTradeStream.hpp"
#include "GameCore/Player/Trade.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Hash;
using init::Id;
using Stream = init::PlayerTradeStream;
using Rates = Trade::PlayerRates;
using Trade::Amounts;
using MessageStream::Read;
using MessageStream::Write;

constexpr Hash yields[]{0xc0000011, 0x80000022};
constexpr Hash improvements[]{91, 92};
constexpr Hash terrains[]{71, 72};

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

template<class Error>
void reject(auto operation) {
    try { operation(); }
    catch (const Error&) { return; }
    throw std::runtime_error("expected trade stream rejection");
}

void put(std::ostream& out, auto... values) { (Write(out, values), ...); }

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Instance& owner = game.players[0];
    init::GrantPlayer& roster = grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources stock{Economic{100}, {}};
    PlayerUpkeep active{techs, roster.techs, roster.treasury, culture, roster.culture, influence, stock};
    Test::PlayerArchiveFixture sync;
    GameCore::Trade::Manager manager{map};
    GameCore::Player::Trade& state = manager.players.try_emplace(0, &sync).first->second;
    Stream stream{owner, state, ::yields, improvements, terrains};

    Fixture() {
        game.InitializePlayerManager();
        config.slots[0] = GameCore::Configuration::Player::Instance{3, 20, 30, init::major};
        game.ManagerInitializePlayer(0, -1);
        owner.upkeep = &active;
        active.trade.emplace(manager, 0);
        state.Initialize(0, true, {2, 2, 2});
        manager.gameplay = &gameplay;
        gameplay.Initialize(144);
        map_rng.Initialize(89);
    }

    void no_draws() const {
        check(!gameplay.calls && !map_rng.calls && gameplay.seed == 144 && map_rng.seed == 89,
              "unexpected trade stream RNG draw");
    }
};

void lists() {
    Fixture f;
    auto& s = f.stream;
    check(s.ImprovementIndex(0) == 0 && s.ImprovementIndex(92) == 1 &&
          s.ImprovementIndex(71) == -1, "improvement index, hash and miss");
    check(s.TerrainIndex(1) == 1 && s.TerrainIndex(71) == 0 && s.TerrainIndex(92) == -1,
          "terrain index, hash and miss");
    std::stringstream wire;
    std::ostringstream expected;
    put(expected, 2, yields[0], -257, yields[1], 333);
    check(&s.WriteList(wire, {-257, 333}) == &wire && wire.str() == expected.str(), "list wire order");
    reject<std::invalid_argument>([&] { s.WriteList(wire, {1}); });

    Amounts row{4, 5, 6};
    std::stringstream partial;
    put(partial, 3, 1, 25, 90, 33, yields[1], -2);
    check(&s.ReadList(partial, row) == &partial && row == Amounts{0, -2} && partial.peek() == EOF,
          "list reset, discard missing yield and replace duplicate");
    check(&s.ReadVersionedList(wire, row, 11, 12, {7, 8}) == &wire && row == Amounts{7, 8} &&
          wire.tellg() == 0, "missing list uses supplied default");
    s.ReadVersionedList(wire, row, 12, 12, {});
    check(row == Amounts{-257, 333}, "read list at version threshold");
    reject<std::runtime_error>([&] { s.ReadList(wire, row); });
    reject<std::runtime_error>([&] { s.ReadVersionedList(wire, row, 13, 12, {}); });

    Stream::History fallback(64), flags(64);
    fallback[5] = true;
    std::stringstream history;
    put(history, 64);
    for (int i = 0; i < 64; ++i) Write(history, i == 63);
    s.ReadHistory(history, flags, 34, 35, fallback);
    check(flags == fallback && history.tellg() == 0, "history fallback");
    s.ReadHistory(history, flags, 35, 35, fallback);
    check(flags[63] && !flags[5] && history.peek() == EOF, "history replace");
    std::stringstream malformed;
    put(malformed, 1, true);
    reject<std::invalid_argument>([&] { s.ReadHistory(malformed, flags, 35, 35, fallback); });
    f.no_draws();
}

void tables() {
    Fixture f;
    auto& s = f.stream;
    auto& p = f.state;
    for (bool land : {false, true}) {
        const auto table = land ? &Rates::destination_domestic_terrain : &Rates::origin_improvement;
        const auto keys = land ? terrains : improvements;
        auto& rows = p.rates.*table;
        rows[1][0].raw = 17;
        rows[0][1].raw = -34;
        std::stringstream wire;
        std::ostringstream expected;
        put(expected, 2, keys[0], 2, yields[0], 0, yields[1], -34,
            keys[1], 2, yields[0], 17, yields[1], 0);
        check((land ? s.WriteTerrains(wire, table) : s.WriteImprovements(wire, table)) &&
              wire.str() == expected.str(), "nested definition and yield order");
        std::ostream bad(nullptr);
        reject<std::runtime_error>([&] {
            if (land) s.WriteTerrains(bad, table);
            else s.WriteImprovements(bad, table);
        });

        std::stringstream duplicate;
        put(duplicate, 3, 0, 1, yields[1], 21, 999, 1, 1, 345, keys[0], 1, yields[0], 7);
        check((land ? s.ReadTerrains(duplicate, table) : s.ReadImprovements(duplicate, table)) &&
              duplicate.peek() == EOF && rows[0][0].raw == 7 && rows[1][0].raw == 17 && !rows[0][1].raw,
              "duplicate replaces entire row, missing keys retain rates and unknown keys consume a list");
        reject<std::runtime_error>([&] {
            if (land) s.ReadTerrains(duplicate, table);
            else s.ReadImprovements(duplicate, table);
        });

        const auto read_versioned = [&](Id version) {
            return land ? s.ReadVersionedTerrains(wire, table, version, 19, {777, -999})
                        : s.ReadVersionedImprovements(wire, table, version, 19, {777, -999});
        };
        check(read_versioned(18) && wire.tellg() == 0 && rows[0][0].raw == 777 && rows[1][0].raw == 777 &&
              rows[0][1].raw == -999 && rows[1][1].raw == -999, "versioned table fallback for each definition");
        check(read_versioned(19) && wire.peek() == EOF && !rows[0][0].raw && rows[1][0].raw == 17 &&
              rows[0][1].raw == -34 && !rows[1][1].raw, "read versioned table");
        reject<std::runtime_error>([&] { read_versioned(20); });
    }
    f.no_draws();
}

// Independently assemble the historical body. Distinct values also make
// interchanged fields observable in the current writer.
std::string body(Id v) {
    std::ostringstream out;
    put(out, v, 0, -1);
    if (v >= 9) Write(out, 2);
    if (v >= 2) Write(out, 3);
    if (v >= 10) Write(out, 4);
    if (v >= 14) Write(out, 5);
    if (v >= 15) Write(out, 6);
    if (v >= 21) Write(out, 7);
    if (v >= 22) Write(out, 8);
    if (v >= 2) put(out, 9, 10);
    if (v >= 24) Write(out, 11);
    if (v >= 29) Write(out, 12);
    if (v >= 28) Write(out, 13);
    if (v >= 26) put(out, 14, -15);
    if (v >= 35) {
        for (int bit : {4, 63}) {
            Write(out, 64);
            for (int i = 0; i < 64; ++i) Write(out, bit == i);
        }
    }
    auto row = [&](int value) { put(out, 2, yields[0], value, yields[1], -value); };
    row(101);
    row(102);
    if (v >= 30) row(103);
    row(104);
    if (v >= 5) { row(105); row(106); }
    if (v >= 34) row(107);
    if (v >= 6) row(108);
    if (v >= 8) { row(109); row(110); }
    if (v >= 33) { row(111); row(112); }
    row(113);
    if (v >= 3) Write(out, -114);
    if (v >= 4) row(115);
    if (v >= 7) { row(116); row(117); }
    if (v >= 25) row(118);
    if (v >= 32) row(119);
    if (v >= 27) row(120);
    if (v >= 18) { row(121); row(122); }
    if (v == 11) put(out, 3, std::int16_t{-1}, std::int16_t{23}, std::int16_t{45});
    if (v >= 12) for (int i = 0; i < 64; ++i) row(200 + i);
    if (v == 16) for (int i = 0; i < 4; ++i) row(300 + i);
    auto table = [&](const Hash* keys, int value) {
        put(out, 2, keys[0]);
        row(value);
        Write(out, keys[1]);
        row(value + 1);
    };
    if (v >= 17) { table(improvements, 310); table(improvements, 320); }
    if (v >= 31) table(improvements, 330);
    if (v >= 13) row(340);
    if (v >= 20) { table(terrains, 410); table(terrains, 420); }
    if (v >= 19) { table(terrains, 430); table(terrains, 440); }
    if (v >= 23) put(out, -25, 26, 27);
    return out.str();
}

void versions() {
    Fixture f;
    auto& p = f.state;
    p.met.insert(7);
    p.range_changed = [] { throw std::runtime_error("range effect during load"); };
    for (int v = 35; v > 0; --v) {
        f.owner.ever_alive = v % 2;
        const auto bytes = body(v);
        std::istringstream in(bytes + "!");
        check(&f.stream.ReadTrade(in) == &in && in.get() == '!', "trade version alignment");
        check(f.sync.active && f.sync.active->GetID() == p.archive_id &&
              f.sync.value<Rates::Column>("m_axFlatYieldBonus")[0].raw == 101 &&
              f.sync.value<Rates::Table>("m_axFlatYieldBonusPerPlayer")[63][1].raw == -263 * (v >= 12),
              "trade stream reuses both registered vectors and nested tables");
        check(p.GetPlayer() == 0 && p.archive_id == (v % 2 ? 0x230000u : init::none) &&
              p.met.contains(7) && p.range_changed, "initialize trade only");
        check(p.capacity == -1 && p.last_capacity == (v >= 9 ? 2 : -1) &&
              p.extra_range == 3 * (v >= 2) && p.improved_level == 4 * (v >= 10) &&
              p.immediate_post == 5 * (v >= 14) && p.gain_radius == 6 * (v >= 15) &&
              p.anyone_plunder_favor == 7 * (v >= 21) && p.anyone_trade_to_favor == 8 * (v >= 22) &&
              p.extra_land == 9 * (v >= 2) && p.extra_water == 10 * (v >= 2) &&
              p.free_tech == 11 * (v >= 24) && p.free_civic == 12 * (v >= 29) &&
              p.meeting_capacity == 13 * (v >= 28) && p.forbid_domestic_land == 14 * (v >= 26) &&
              p.forbid_international_land == -15 * (v >= 26), "counter versions");
        check(p.granted_civic[4] == (v == 35) && p.granted_tech[63] == (v == 35) &&
              !p.granted_civic[63] && !p.granted_tech[4], "first post history order");
        const auto& r = p.rates;
        check(r.flat[0].raw == 101 && r.domestic[0].raw == 102 && r.city_state[0].raw == 103 * (v >= 30) &&
              r.international[0].raw == 104 && r.domestic_overseas[0].raw == 105 * (v >= 5) &&
              r.international_overseas[0].raw == 106 * (v >= 5) && r.cultural[0].raw == 107 * (v >= 34) &&
              r.city_state_district[0].raw == 108 * (v >= 6) && r.ally_origin[0].raw == 109 * (v >= 8) &&
              r.ally_destination[0].raw == 110 * (v >= 8) && r.suzerain_origin[0].raw == 111 * (v >= 33) &&
              r.suzerain_destination[0].raw == 112 * (v >= 33) && r.give_foreign[0].raw == 113,
              "trade bonus order");
        check(p.progress_divisor == -114 * (v >= 3) && r.domestic_specialty[0].raw == 115 * (v >= 4) &&
              r.foreign_post[0].raw == 116 * (v >= 7) && r.own_post[0].raw == 117 * (v >= 7) &&
              r.path_tile[0].raw == 118 * (v >= 25) && r.per_follower[0].raw == 119 * (v >= 32) &&
              r.international_multiplier[0].raw == (v >= 27 ? 120 : 256) &&
              r.origin_multiplier[0].raw == (v >= 18 ? 121 : 256) &&
              r.destination_multiplier[0].raw == (v >= 18 ? 122 : 256), "trade modifier defaults");
        check(p.GetYieldForPlayer(1, 63) == -263 * (v >= 12) &&
              p.GetOriginYieldPerImprovementAtDestination(0, 1) == 311 * (v >= 17) &&
              p.GetDestinationYieldPerImprovementAtDestination(1, 0) == -320 * (v >= 17) &&
              p.GetInternationalYieldPerImprovementAtOrigin(1, 1) == -331 * (v >= 31) &&
              r.international_specialty[0].raw == 340 * (v >= 13), "player and improvement rules");
        check(p.GetOriginYieldPerTerrainForDomestic(0, 0) == 410 * (v >= 20) &&
              p.GetDestinationYieldPerTerrainForDomestic(1, 1) == -421 * (v >= 20) &&
              p.GetOriginYieldPerTerrainForInternational(0, 1) == 431 * (v >= 19) &&
              p.GetDestinationYieldPerTerrainForInternational(1, 0) == -440 * (v >= 19) &&
              p.majors_disabled == -25 * (v >= 23) && p.minors_disabled == 26 * (v >= 23) &&
              p.domestic_disabled == 27 * (v >= 23), "terrain and disabled route versions");
        if (v == 35) {
            std::ostringstream out;
            check(&f.stream.WriteTrade(out) == &out && out.str() == bytes, "version 35 wire bytes");
        }
    }
    check(f.owner.GetTrade() == &p && p.GetFlatYieldBonus(1) == -101, "live loaded state");
    f.no_draws();
}

void failures() {
    Fixture f;
    auto& p = f.state;
    p.capacity = 91;
    std::stringstream wrong;
    put(wrong, 35, 1);
    reject<std::invalid_argument>([&] { f.stream.ReadTrade(wrong); });
    check(p.capacity == 91, "owner mismatch before reset");
    const auto bytes = body(35);
    std::istringstream truncated(bytes.substr(0, bytes.size() - 1));
    reject<std::runtime_error>([&] { f.stream.ReadTrade(truncated); });
    check(p.capacity == -1 && p.minors_disabled == 26 && p.domestic_disabled == 0,
          "completed fields retained on short read");
    p.definitions.yields = 1;
    std::ostringstream out;
    reject<std::invalid_argument>([&] { f.stream.WriteTrade(out); });
    check(out.str().empty(), "invalid catalog wrote a prefix");
    p.Initialize(-1, false, {2, 2, 2});
    f.stream.WriteTrade(out);
    check(out.str().substr(4, 4) == std::string(4, '\xff'), "null parent sentinel");
    f.no_draws();
}

void player_body() {
    Fixture f;
    init::PlayerStream player{f.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{f.owner};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.trade_stream = &f.stream;
    using Part = init::PlayerPart;
    auto write = [](Part part, auto& out, const auto&) {
        check(part != Part::trade, "delegated trade writer");
        Write(out, part);
        return true;
    };
    auto read = [](Part part, auto& in, auto&) {
        Part actual;
        Read(in, actual);
        return part == actual && part != Part::trade;
    };
    std::stringstream wire;
    f.owner.EditTrade()->ChangeFlatYieldBonus(1, -513);
    player.WritePlayer(wire, f.owner, records, write);
    f.state.Reset({});
    player.ReadPlayer(wire, f.owner, records, read);
    check(wire.peek() == EOF && f.owner.GetTrade()->GetFlatYieldBonus(1) == -513, "embedded player trade");
    GameCore::Player::Trade other;
    other.Initialize(0, true, {2, 2, 2});
    Stream mismatch{f.owner, other, yields, improvements, terrains};
    records.trade_stream = &mismatch;
    reject<std::invalid_argument>([&] { player.WritePlayer(wire, f.owner, records, write); });
    reject<std::invalid_argument>([&] { player.ReadPlayer(wire, f.owner, records, read); });
    f.no_draws();
}

// Feed the concatenated owner spans, in trace order, for benchmark then
// captured, followed by the v22 input. All three use the first catalog.
void archived(std::istream& input) {
    Fixture f;
    std::vector<Hash> y, improvements, terrains;
    std::vector<std::string> benchmark;
    for (int file = 0; file < 3; ++file) {
        for (int i = 0; i < 43; ++i) {
            const auto id = i < 41 ? i : i + 21;
            std::string bytes(file == 2 ? 12696 : 15584, '\0');
            check(bool(input.read(bytes.data(), bytes.size())), "missing archived trade bytes");
            std::istringstream in(bytes);
            if (benchmark.empty()) {
                auto catalog = [&](int offset, Hash size, int skip) {
                    in.seekg(offset);
                    Hash count;
                    Read(in, count);
                    check(count == size, "trade catalog count");
                    std::vector<Hash> keys(count);
                    for (auto& key : keys) {
                        Read(in, key);
                        in.ignore(skip);
                    }
                    return keys;
                };
                y = catalog(204, 6, 4);
                improvements = catalog(4628, 42, 52);
                terrains = catalog(11748, 17, 52);
                in.seekg(0);
            }
            GameCore::Player::Instance player;
            player.id = id;
            player.ever_alive = true;
            Stream stream{player, f.manager.players[id], y, improvements, terrains};
            stream.ReadTrade(in);
            std::ostringstream out;
            stream.WriteTrade(out);
            if (file == 0) benchmark.push_back(bytes);
            check(in.peek() == EOF, "archived trade component alignment");
            check(out.str() == (file == 2 ? benchmark[i] : bytes), "archived trade component differs");
            if (!id) check(stream.state.capacity == 14 && stream.state.last_capacity == 14 &&
                           stream.state.GetFlatYieldBonus(1) == 512 && stream.state.GetFlatYieldBonus(2) == 1280,
                           "archived capacity and flat yields");
        }
    }
    check(input.peek() == EOF, "unexpected archive tail");
    f.no_draws();
    std::cout << "Matched " << 2 * benchmark.size() << " v35 trade records ("
              << 2 * 15584 * benchmark.size() << " bytes) and " << benchmark.size() << " v22 conversions\n";
}
} // namespace

int main(int argc, char** argv) try {
    lists();
    tables();
    versions();
    failures();
    player_body();
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archived(std::cin);
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
