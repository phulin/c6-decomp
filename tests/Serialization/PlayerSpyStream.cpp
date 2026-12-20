#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Player/SpyRecords.hpp"
#include "Serialization/PlayerSpyStream.hpp"

#include "GameCore/Player/Elimination.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"
#include "SpyEffectFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Id;
using init::Hash;
using GameCore::UnitPromotionTypes;
using GameCore::PlayerTypes;
using SpyRecords::Promotions;
using MessageStream::Write;
using MessageStream::Read;
using Ids = std::vector<Id>;
constexpr Hash promotions[]{0xe0123456, 0x87654321};
constexpr Hash operation = 0xfedcab01, type = 0xdead0001, controller = 0xf000002a, previous = 0xfe040005;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class Error = std::runtime_error, class F>
void reject(F call) {
    try { call(); }
    catch (const Error&) { return; }
    throw std::runtime_error("expected espionage stream rejection");
}

template<class... T>
std::string fields(T... values) {
    std::ostringstream out;
    (Write(out, values), ...);
    return out.str();
}

struct Fixture {
    GameCore::Random gameplay;
    GameCore::XP2::Unit::Commands::Manager manager;
    UnitCommands::Codec commands{manager, promotions};
    UnitOperations::Definitions definitions{{{0x12345678}, {operation}}};
    GameCore::Player::Espionage state{0};
    Elimination::Captivity captivity;
    init::PlayerSpyStream codec{state, captivity, commands, definitions};

    Fixture() {
        gameplay.Initialize(262);
        state.report_mission = [&](Hash, Hash, Id, Id) { gameplay.Get(10); };
        state.city_at = [&](PlotCoord) { gameplay.Get(10); return WorkerCityID{1, 8}; };
        state.notify = [&](Id, const auto&) { gameplay.Get(10); };
    }

    void unchanged() const {
        check(gameplay.seed == 262 && !gameplay.calls && !gameplay.resets, "unexpected gameplay RNG use");
    }
};

void references() {
    Fixture f;
    auto& c = f.codec;
    check(c.OperationHash(1) == operation && c.OperationHash(operation) == operation &&
          c.OperationHash(2) == UINT32_MAX && c.OperationHash(UINT32_MAX) == UINT32_MAX,
          "index or known hash on write");
    check(c.OperationIndex(0) == 0 && c.OperationIndex(operation) == 1 &&
          c.OperationIndex(2) == -1 && c.OperationIndex(UINT32_MAX) == -1, "resolve or map to none");
    std::stringstream io;
    c.WriteOperation(io, 1);
    c.WriteOperation(io, 9);
    c.WriteResult(io, INT32_MIN);
    c.WritePromotions(io, Promotions({1, 0, 1, 20}));
    check(io.str() == fields(operation, -1, INT32_MIN, 4, promotions[1], promotions[0], promotions[1], -1),
          "operation and promotion hashes with raw result");
    check(c.ReadVersionedOperation(io, 8, 9, 37) == 37 && io.tellg() == 0 &&
          c.ReadVersionedOperation(io, 9, 9, 37) == 1 && c.ReadVersionedOperation(io, 10, 9, 37) == -1,
          "absent and unknown references differ");
    Id result;
    c.ReadResult(io, result);
    auto rows = Promotions({99});
    c.ReadPromotions(io, rows);
    check(result == INT32_MIN && std::ranges::equal(rows, Promotions({1, 0, 1, -1})),
          "ordered duplicate promotions");
    std::istringstream removed(fields(2, 1, 999));
    c.ReadPromotions(removed, rows);
    check(std::ranges::equal(rows, Promotions({1, -1})), "removed promotion");
    std::istringstream saved(fields(promotions[0], 1, promotions[1]));
    UnitPromotionTypes id{3};
    c.ReadVersionedPromotion(saved, id, 6, 7, UnitPromotionTypes(5));
    c.ReadVersionedPromotions(saved, rows, 7, 8, Promotions({19, 30}));
    check(id == UnitPromotionTypes(5) && std::ranges::equal(rows, Promotions({19, 30})) && saved.tellg() == 0,
          "absent promotion defaults");
    c.ReadVersionedPromotion(saved, id, 7, 7, UnitPromotionTypes(5));
    c.ReadVersionedPromotions(saved, rows, 8, 8, rows);
    check(id == UnitPromotionTypes(0) && std::ranges::equal(rows, Promotions({1})) && saved.peek() == EOF,
          "versioned promotion definitions");
    reject([&] { c.ReadVersionedPromotion(saved, id, 7, 7, UnitPromotionTypes(5)); });
    reject([&] { c.ReadVersionedPromotions(saved, rows, 8, 8, rows); });
    reject([&] { c.ReadResult(io, result); });
    reject([&] { c.ReadVersionedOperation(io, 9, 9, -1); });
    reject([&] { c.ReadPromotions(io, rows); });
    check(rows.empty(), "clear before reading count");
    std::istringstream truncated(fields(3, promotions[1]));
    reject([&] { c.ReadPromotions(truncated, rows); });
    check(rows.size() == 2 && rows[0] == UnitPromotionTypes(1),
          "in-place promotion read appends the next slot before decoding it");
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteOperation(bad, 1); });
    reject([&] { c.WriteResult(bad, 3); });
    reject([&] { c.WritePromotions(bad, Promotions({0})); });
    f.unchanged();
}

const auto prisoner = SpyRecords::Captive(2, type, 10, 3, {1, 1}, 0);
const auto traveler = SpyRecords::Traveler(type, 6, 2, 35, 15, controller, {14, 20}, 1, {1, 0}, previous);
constexpr WorkerCityID source_city{1, 8};
const auto source = SpyRecords::Source(source_city, 15);

void prisoners() {
    Fixture f;
    auto& c = f.codec;
    std::stringstream wire;
    c.WriteCaptured(wire, prisoner);
    check(wire.str() == fields(17, 2, type, 10, 3, promotions[0], 2, promotions[1], promotions[1]),
          "captured single promotion and vector independent");
    GameCore::Player::CapturedSpy spy{};
    c.ReadCaptured(wire, spy);
    check(spy.m_eOwningPlayer == PlayerTypes(2) && spy.m_eUnitTypeHash == type && spy.m_iNameIndex == 10 && spy.m_iLevel == 3 &&
          spy.m_ePromotion == UnitPromotionTypes(0) && std::ranges::equal(spy.m_ePromotions, Promotions({1, 1})),
          "captured current state");
    std::istringstream old(fields(6, -1, 54, 7, 3, type, 5, 4, promotions[1], 8, 1, type, 8, 3, -1, 0));
    c.ReadCaptured(old, spy);
    check(spy.m_eOwningPlayer == PlayerTypes(-1) && spy.m_iNameIndex == 54 && !spy.m_eUnitTypeHash && spy.m_iLevel == 1 &&
          spy.m_ePromotion == UnitPromotionTypes(-1) && std::ranges::equal(spy.m_ePromotions, Promotions({1, 1})),
          "pre-7 defaults retain vector");
    c.ReadCaptured(old, spy);
    check(spy.m_eOwningPlayer == PlayerTypes(3) && spy.m_eUnitTypeHash == type && spy.m_iNameIndex == 5 && spy.m_iLevel == 4 &&
          spy.m_ePromotion == UnitPromotionTypes(1) && std::ranges::equal(spy.m_ePromotions, Promotions({1, 1})),
          "single legacy promotion");
    c.ReadCaptured(old, spy);
    check(spy.m_ePromotions.empty() && spy.m_ePromotion == UnitPromotionTypes(-1) && old.peek() == EOF,
          "empty v8 vector");
    reject([&] { c.ReadCaptured(old, spy); });
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteCaptured(bad, spy); });
    f.unchanged();
}

void travelers() {
    Fixture f;
    auto& c = f.codec;
    std::stringstream wire;
    c.WriteOffMap(wire, traveler);
    check(wire.str() == fields(17, type, 6, 2, 35, 15, 14, 20, 1, controller, 2,
                               promotions[1], promotions[0], previous), "off-map field order");
    GameCore::Player::OffMapSpy spy;
    c.ReadOffMap(wire, spy);
    check(spy == traveler && wire.peek() == EOF, "off-map current state");
    for (Id v = 3; v <= 17; ++v) {
        std::string bytes = fields(v, type, 6, 2);
        if (v >= 12) bytes += fields(35);
        if (v < 13) bytes += fields(promotions[1]);
        bytes += fields(15, 14, 20);
        if (v >= 13) bytes += fields(1);
        if (v >= 5) bytes += fields(controller);
        if (v >= 8) bytes += fields(2, promotions[1], promotions[0]);
        if (v >= 14) bytes += fields(previous);
        auto expected = traveler;
        if (v < 12) expected.m_iExperiencePoints = 0;
        if (v < 13) expected.m_eReturnCityOwner = PlayerTypes(-1);
        if (v < 5) expected.m_aiController = UINT32_MAX;
        if (v < 8) expected.m_ePromotions = Promotions({9});
        if (v < 14) expected.m_iOldUnitID = UINT32_MAX;
        spy.m_ePromotions = Promotions({9});
        std::istringstream in(bytes + "!");
        c.ReadOffMap(in, spy);
        check(spy == expected && in.get() == '!', "off-map historical alignment and defaults");
    }
    std::istringstream short_input(wire.str().substr(0, wire.str().size() - 1));
    spy.m_iOldUnitID = 19;
    reject([&] { c.ReadOffMap(short_input, spy); });
    check(spy.m_iOldUnitID == 19, "short final ID");
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteOffMap(bad, traveler); });
    f.unchanged();
}

GameCore::Player::MissionHistoryRecord mission() {
    GameCore::Player::MissionHistoryRecord row;
    row.name = 6;
    row.operation = 1;
    row.city = 8;
    row.target = 1;
    row.plot = 34;
    row.turn = 12;
    row.result = 2;
    row.escape_result = -1;
    row.level = 3;
    row.extra = 54;
    return row;
}

void missions() {
    Fixture f;
    auto& c = f.codec;
    std::stringstream wire;
    c.WriteMission(wire, mission());
    check(wire.str() == fields(17, 6, operation, 8, 1, 34, 12, 2, -1, 3, 54), "history field order");
    GameCore::Player::MissionHistoryRecord row;
    c.ReadMission(wire, row);
    check(row == mission(), "history with collection index");
    for (Id v : {8, 9, 10, 11, 14, 15}) {
        auto expected = mission();
        auto bytes = fields(v, 6);
        if (v >= 9) bytes += fields(operation);
        else expected.operation = -1;
        bytes += fields(8, 1);
        if (v >= 15) bytes += fields(34);
        else expected.plot = -1;
        bytes += fields(12, 2, -1, 3);
        if (v >= 11) bytes += fields(54);
        else expected.extra = -1;
        std::istringstream in(bytes);
        c.ReadMission(in, row);
        check(row == expected && in.peek() == EOF, "historical mission defaults");
    }
    reject([&] { c.ReadMission(wire, row); });
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteMission(bad, row); });
    f.unchanged();
}

void sources_and_yields() {
    Fixture f;
    auto& c = f.codec;
    std::stringstream wire;
    c.WriteSource(wire, SpyRecords::Source({-1, previous}, -35));
    c.WriteCounterYield(wire, {2, -5, 3});
    c.WriteTargetYield(wire, {GameCore::YieldTypes{-1}, 44});
    check(wire.str() == fields(17, -1, previous, -35, 17, 2, -5, 3, 17, -1, 44),
          "signed yield ordinals and unsigned city");
    GameCore::Player::CityWithSources city;
    GameCore::Player::Espionage::CounterYield counter;
    GameCore::Player::TargetCitySpyYieldPercent target;
    c.ReadSource(wire, city);
    c.ReadCounterYield(wire, counter);
    c.ReadTargetYield(wire, target);
    check(city == SpyRecords::Source({-1, previous}, -35) && counter.yield == 2 &&
          counter.amount == -5 && counter.divisor == 3 && target.m_eYieldType == GameCore::YieldTypes{-1} && target.m_iPercent == 44,
          "restore plain records");
    reject([&] { c.ReadSource(wire, city); });
    reject([&] { c.ReadCounterYield(wire, counter); });
    reject([&] { c.ReadTargetYield(wire, target); });
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { c.WriteSource(bad, city); });
    reject([&] { c.WriteCounterYield(bad, counter); });
    reject([&] { c.WriteTargetYield(bad, target); });
    f.unchanged();
}

void populate(Fixture& f) {
    auto& s = f.state;
    s.capacity = 7;
    f.captivity.spies = {prisoner};
    s.off_map = {traveler};
    s.sources = {source};
    s.global_offense = -2;
    s.global_defense = 5;
    s.extra_boosts = 3;
    s.history = {mission()};
    s.counter_yields = {{4, 9, 2}};
    s.target_yields = {{GameCore::YieldTypes{3}, -21}};
}

void effect_roundtrip() {
    Fixture f;
    Test::PlayerAmountFixture live;
    live.upkeep.espionage = &f.state;
    live.roster.grants.movement.civilization_level = init::major;
    auto capacity = Test::SpyEffect<GameEffects::Effects::GrantSpy>(live, {{"Amount", "2"}});
    auto defense = Test::SpyEffect<GameEffects::Effects::AdjustPlayerSpyBonus>(
        live, {{"Offense", "false"}, {"Amount", "4"}});
    check(capacity->Apply(live.recipient, 0) && defense->Apply(live.recipient, 0), "apply before save");
    std::stringstream wire;
    f.codec.WriteEspionage(wire);
    f.state.Reset(f.captivity);
    f.codec.ReadEspionage(wire);
    check(f.state.capacity == 2 && f.state.GetGlobalDefenseBonus() == 4 &&
          capacity->Remove(live.recipient, 0) && defense->Remove(live.recipient, 0) &&
          !f.state.capacity && !f.state.GetGlobalDefenseBonus(), "remove against restored spy counters");
    f.unchanged();
}

void versions() {
    Fixture f;
    auto& s = f.state;
    auto& c = f.codec;
    populate(f);
    std::stringstream wire;
    c.WriteEspionage(wire);
    check(wire.str() == fields(17, 7, 1, 17, 2, type, 10, 3, promotions[0], 2, promotions[1], promotions[1],
                               1, 17, type, 6, 2, 35, 15, 14, 20, 1, controller, 2, promotions[1],
                               promotions[0], previous, 1, 17, 1, 8, 15, -2, 5, 3, 1, 17, 6, operation,
                               8, 1, 34, 12, 2, -1, 3, 54, 1, 17, 4, 9, 2, 1, 17, 3, -21),
          "current component byte order");
    s.Reset(f.captivity);
    s.archive_id = 0xfade;
    c.ReadEspionage(wire);
    const auto* held = f.captivity.GetCapturedSpy(2, 10);
    check(wire.peek() == EOF && s.capacity == 7 && s.GetGlobalOffenseBonus() == -2 &&
          s.GetGlobalDefenseBonus() == 5 && s.GetExtraStealTechBoosts() == 3 &&
          held && std::ranges::equal(held->m_ePromotions, Promotions({1, 1})) && s.GetNumSpiesOffMap() == 1 &&
          s.GetNthOffMapSpy(0) == traveler && s.GetSourceTurnsRemaining(&source_city, 14) == 1 &&
          s.GetMissionHistories().at(0) == mission() && s.GetTargetCitySpyYieldPercent(GameCore::YieldTypes{3}) == -21 &&
          s.GetCounterSpyYieldAwardPerLevel(4) == 1152 && s.archive_id == 0xfade, "live fields after load");
    for (Id v = 1; v <= 17; ++v) {
        populate(f);
        auto bytes = fields(v, -8, 0);
        if (v >= 3) bytes += fields(0);
        if (v >= 4) bytes += fields(0);
        if (v >= 2) bytes += fields(6, 7);
        if (v >= 6) bytes += fields(-3);
        if (v >= 10) bytes += fields(0);
        if (v >= 16) bytes += fields(0);
        if (v >= 17) bytes += fields(0);
        std::istringstream in(bytes + "!");
        c.ReadEspionage(in);
        check(in.get() == '!' && s.capacity == -8 && f.captivity.spies.empty() &&
              s.off_map.empty() == (v >= 3) && s.sources.empty() == (v >= 4) &&
              s.global_offense == (v >= 2 ? 6 : 0) && s.global_defense == (v >= 2 ? 7 : 0) &&
              s.extra_boosts == (v >= 6 ? -3 : 0) && s.history.empty() == (v >= 10) &&
              s.counter_yields.empty() == (v >= 16) && s.target_yields.empty() == (v >= 17),
              "omitted vectors retained while absent bonuses reset");
    }
    // Independent nested versions inside a newer component.
    std::istringstream mixed(fields(17, 9, 1, 6, 5, 10, 1, 4, type, 4, 2, promotions[1], -1,
                                    -9999, -9999, 0, 1, 2, 3, 0, 0, 0));
    c.ReadEspionage(mixed);
    check(mixed.peek() == EOF && f.captivity.spies.at(0).m_eUnitTypeHash == 0 && s.off_map.at(0).m_ePromotions.empty() &&
          s.off_map[0].m_iReturnTurn == -1 && s.off_map[0].m_iOldUnitID == UINT32_MAX,
          "component version independent of record version");
    // Short reads preserve mutations through the last completed scalar.
    populate(f);
    std::istringstream bad(fields(17, 19, 0, 1, 17, type, 22));
    reject([&] { c.ReadEspionage(bad); });
    check(s.capacity == 19 && f.captivity.spies.empty() && s.off_map.at(0).m_iNameIndex == 22 &&
          s.sources.at(0) == source && s.global_offense == -2, "in-place loading stops at failure");
    std::ostringstream broken;
    broken.setstate(std::ios::badbit);
    reject([&] { c.WriteEspionage(broken); });
    f.unchanged();
}

void player_body() {
    Fixture f;
    Test::ConstructionFixture world;
    world.game.InitializePlayerManager();
    auto& player = *world.game.AllocateInstance(0);
    player.game = &world.game;
    auto& owner = world.grants.State(0);
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Economic{100}, {}};
    PlayerUpkeep upkeep{world.techs, owner.techs, owner.treasury, world.culture, owner.culture,
                        influence, resources};
    auto& s = f.state;
    player.upkeep = &upkeep;
    upkeep.espionage = &s;
    s.parent = &player;
    init::PlayerStream stream{world.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.spy_stream = &f.codec;
    using Part = init::PlayerPart;
    auto writer = [](Part part, auto& out, const auto&) {
        check(part != Part::espionage, "delegated bound espionage writer");
        Write(out, part);
        return true;
    };
    populate(f);
    std::stringstream wire;
    stream.WritePlayer(wire, player, records, writer);
    s.Reset(f.captivity);
    stream.ReadPlayer(wire, player, records, [&](Part part, auto& in, auto& p) {
        Part marker;
        Read(in, marker);
        if (part == Part::culture) check(s.off_map.empty(), "read too early");
        if (part == Part::religion)
            check(p.GetEspionage()->GetNumSpiesOffMap() == 1 && f.captivity.GetCapturedSpy(2, 10),
                  "espionage restored before religion");
        return part != Part::espionage && part == marker;
    });
    check(wire.peek() == EOF && s.GetPlayer().GetID() == 0, "bound stream consumed");
    f.unchanged();

    // A saved choice follows the previous unit ID on return, preventing a redraw.
    PromotionUnitType types[]{{9, 1}};
    PromotionType defs[]{{9}, {9}};
    PlayerPromotions choices{f.gameplay, 3, types, defs, {}, {{0, 0}, {1, 0}}, {{1, previous}}};
    auto& unit = owner.units.try_emplace(27u, 0, 0, 27u).first->second;
    bool ready = false, notify = false;
    GameCore::Unit::Experience xp{unit, unit.health, choices, ready, notify};
    SpyUnit spy{xp};
    auto* placed = &spy;
    s.city_at = [](PlotCoord p) {
        check(p == traveler.m_kReturnLocation, "loaded destination");
        return source_city;
    };
    s.init_unit = [&](Id id, PlotCoord p, Hash hash, bool flag) {
        check(id == 0 && p == traveler.m_kReturnLocation && hash == type && flag, "loaded placement");
        return placed;
    };
    s.notify = {};
    player.EditEspionage()->DoTurn(15);
    check(s.sources.empty() && s.off_map.empty() && ready && notify && xp.GetVeteranName() == 6 &&
          xp.GetLevel() == 2 && xp.GetExperiencePoints() == 27 && std::ranges::equal(xp.GetPromotions(), Promotions({0, 1})) &&
          choices.IsProposedPromotion(27, 1), "turn consumes loaded source, spy, experience and proposals");
    f.unchanged();

    std::stringstream untouched("!");
    s.owner = 1;
    reject<std::invalid_argument>([&] { stream.WritePlayer(untouched, player, records, writer); });
    s.owner = 0;
    GameCore::Player::Instance other{};
    s.parent = &other;
    reject<std::invalid_argument>([&] { stream.ReadPlayer(untouched, player, records, {}); });
    s.parent = &player;
    GameCore::Player::Espionage wrong{0};
    upkeep.espionage = &wrong;
    reject<std::invalid_argument>([&] { stream.ReadPlayer(untouched, player, records, {}); });
    check(untouched.str() == "!" && untouched.tellg() == 0, "reject wrong owner, parent or upkeep before prefix");
    f.unchanged();

    // Version 13 lacks the previous unit ID, so a fresh unit draws choices.
    std::istringstream old(fields(13, type, 6, 2, 35, 15, 14, 20, 1, controller, 0));
    GameCore::Player::OffMapSpy earlier;
    f.codec.ReadOffMap(old, earlier);
    f.unchanged();
    auto& next = owner.units.try_emplace(28u, 0, 0, 28u).first->second;
    bool next_ready = false, next_notify = false;
    GameCore::Unit::Experience next_xp{next, next.health, choices, next_ready, next_notify};
    SpyUnit next_spy{next_xp};
    placed = &next_spy;
    check(s.AddReturningSpy(earlier) == &next_spy && choices.IsProposedPromotion(28, 0) &&
          f.gameplay.seed == 105258484u && f.gameplay.calls == 2 && !f.gameplay.resets,
          "pre-14 return draws once per candidate after loading");
}

void archive() {
    auto take = [] {
        Hash value;
        Read(std::cin, value);
        return value;
    };
    std::vector<Hash> keys(take());
    for (auto& key : keys) key = take();
    std::vector<GameCore::Definition::UnitOperation> rows(take());
    for (auto& row : rows) row.hash = take();
    Fixture f;
    UnitCommands::Codec commands{f.manager, keys};
    UnitOperations::Definitions definitions(std::move(rows));
    init::PlayerSpyStream codec{f.state, f.captivity, commands, definitions};
    while (std::cin.peek() != EOF) {
        f.state.Reset(f.captivity);
        codec.ReadEspionage(std::cin);
        codec.WriteEspionage(std::cout);
        f.unchanged();
    }
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archive();
        return 0;
    }
    references();
    prisoners();
    travelers();
    missions();
    sources_and_yields();
    effect_roundtrip();
    versions();
    player_body();
}
