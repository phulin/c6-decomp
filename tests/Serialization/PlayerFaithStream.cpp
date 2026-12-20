#include "GameCore/Player/Religion/ArchiveValues.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Simulation/Religion/Types.hpp"
#include "PlotRows.hpp"
#include "Serialization/PlayerFaithStream.hpp"

#include "GameCore/Game/GreatPeople/Grants.hpp"
#include "GameCore/Game/Eras.hpp"
#include "Serialization/MessageStream.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Hash;
using init::Id;
using Ids = std::vector<Id>;
using Kind = Simulation::Religion::BeliefYieldType;
using MessageStream::Write;
using MessageStream::Read;
constexpr Hash beliefs[]{0xd0213004, 0xd0213005}, individuals[]{0x8badf00d, 0x7013d521};
constexpr Hash districts[]{0xbbaa3210, 0xbbcc8011}, promotions[]{0x127e9981, 0x11221122};
constexpr Hash classes[]{0xa0a0f00d, 0xb0b0f00d}, yields[]{0xbbaaf00d, 0xe123abcd};
constexpr Hash tech = 0xf0102357, resource = 0x71238001;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

template<class... T>
void put(std::ostream& out, T... values) {
    (Write(out, values), ...);
}

template<class F>
void reject(F operation) {
    try { operation(); }
    catch (const std::invalid_argument&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("expected player stream rejection");
}

struct Fixture {
    World::Religion faith;
    GameCore::Player::Religion player{0};
    GameCore::Game::Techs techs;
    init::PlayerReligionStream religion{player, faith, techs, {districts}, beliefs, individuals, promotions};
    GameCore::Random gameplay;
    GameCore::AI::ValueManager definitions{{0, 1, 0, 0, 0, 1}};
    PlotYield::Player plots;
    GreatPeople::Player owner{0};
    GameCore::Game::GreatPeople people;
    GameCore::Player::GreatPeoplePoints points{people};
    init::GreatPeoplePointsStream gp{points, owner, definitions, classes, yields};

    Fixture() {
        techs.definitions = {{1}};
        techs.definitions.front().hash = tech;
        player.WallAttackCountsByClass().resize(2);
        gameplay.Initialize(771);
        people.gameplay = &gameplay;
        people.classes.resize(2);
        people.yield_count = 2;
        definitions.resources = PlotRows::resources({{resource, 0, "resource"}});
        owner.plot_player = &plots;
        points.Initialize(owner);
    }
};

void enums() {
    Fixture f;
    auto& r = f.religion;
    std::stringstream wire, expected;
    init::WriteYieldType(wire, -7);
    init::WriteBeliefYieldType(wire, Kind::districts);
    r.WriteBelief(wire, 1);
    r.WriteIndividual(wire, Id(individuals[0]));
    f.gp.WriteClass(wire, 0);
    r.WriteBelief(wire, -1);
    r.WriteIndividual(wire, 99);
    f.gp.WriteClass(wire, Id(classes[1]));
    put(expected, -7, 4, beliefs[1], individuals[0], classes[0], -1, -1, classes[1]);
    check(wire.str() == expected.str(), "ordinals, index or hash and invalid sentinels");
    Id y, b, p, c;
    Kind kind;
    init::ReadYieldType(wire, y);
    init::ReadBeliefYieldType(wire, kind);
    r.ReadBelief(wire, b);
    r.ReadIndividual(wire, p);
    f.gp.ReadClass(wire, c);
    check(y == -7 && kind == Kind::districts && b == 1 && p == 0 && c == 0, "scalar lookups");
    r.ReadBelief(wire, b);
    r.ReadIndividual(wire, p);
    f.gp.ReadClass(wire, c);
    check(b == -1 && p == -1 && c == 1 && wire.peek() == EOF, "unresolved enum reads");
    reject([&] { init::ReadYieldType(wire, y); });
    reject([&] { init::ReadBeliefYieldType(wire, kind); });
    reject([&] { r.ReadBelief(wire, b); });
    reject([&] { r.ReadIndividual(wire, p); });
    reject([&] { f.gp.ReadClass(wire, c); });
    reject([&] { init::WriteYieldType(wire, y); });
    reject([&] { init::WriteBeliefYieldType(wire, kind); });
    reject([&] { r.WriteBelief(wire, b); });
    reject([&] { r.WriteIndividual(wire, p); });
    reject([&] { f.gp.WriteClass(wire, c); });
}

void religion_entries() {
    Fixture f;
    auto& r = f.religion;
    std::stringstream wire, expected;
    r.WriteBeliefYield(wire, {Kind::districts, 5, -23, 8, 1});
    r.WriteWorshipModifier(wire, {4, -12, true});
    put(expected, 20, 4, 5, -23, 8, districts[1], 20, 4, -12, true);
    check(expected.str() == wire.str(), "belief yield and worship wire");
    Simulation::Religion::BeliefYield row{};
    WorshipModifier modifier{};
    r.ReadBeliefYield(wire, row);
    r.ReadWorshipModifier(wire, modifier);
    check(row.kind == Kind::districts && row.yield == 5 && row.amount == -23 && row.divisor == 8 &&
          row.district == 1 && modifier.yield == 4 && modifier.percent == -12 && modifier.founder_only,
          "belief yield and worship values");
    put(wire, 4, 2, 3, 4, 5, 5, 0, 3, 4, 5, districts[0]);
    r.ReadBeliefYield(wire, row);
    check(row.district == -1 && row.kind == Kind::foreign_cities, "pre-v5 district");
    r.ReadBeliefYield(wire, row);
    check(row.district == 0 && wire.peek() == EOF, "v5 district");
    reject([&] { r.ReadWorshipModifier(wire, modifier); });
    reject([&] { r.ReadBeliefYield(wire, row); });
    reject([&] { r.WriteWorshipModifier(wire, modifier); });
    reject([&] { r.WriteBeliefYield(wire, row); });
}

std::string religion_wire(int v) {
    std::ostringstream out;
    put(out, v, -774, 77, beliefs[1], 2, -3, 9, 1, 20, 4, 5, -23, 8, districts[0]);
    if (v >= 9) put(out, 1, 20, 4, 15, true, 11);
    put(out, 13);
    if (v >= 11) put(out, 14);
    put(out, -15);
    if (v >= 3) put(out, true);
    if (v >= 10) put(out, true);
    if (v >= 7) put(out, 17);
    if (v >= 6) put(out, 18, 19, 20);
    if (v >= 2) put(out, -21, 22);
    if (v >= 13) put(out, 23);
    if (v >= 4) put(out, 24, tech, 25);
    if (v >= 8) put(out, 26);
    if (v >= 12) put(out, 27);
    if (v >= 18) put(out, 28);
    if (v >= 19) put(out, 29);
    if (v >= 20) put(out, 2, promotions[0], 30, promotions[1], -31);
    if (v >= 15) put(out, 32);
    if (v >= 17) put(out, 33, -34);
    if (v >= 14) put(out, individuals[0]);
    if (v >= 16) put(out, 3, 35, 36, -37);
    return out.str();
}

void religion_versions() {
    for (int v = 1; v <= 20; ++v) {
        Fixture f;
        auto& p = f.player;
        auto values = p.Values();
        values.worship_modifiers = {{1, 55, false}};
        values.strength_by_religion.assign(1, 45);
        p.archive_id = 193;
        p.has_spread_tech = true;
        p.WallAttackCountsByClass().assign(3, 70);
        const auto bytes = religion_wire(v);
        std::istringstream in(bytes + "!");
        f.religion.ReadReligion(in);
        check(in.get() == '!' && f.faith.players[0].GetFaithBalance() == -774 &&
              f.faith.players[0].GetPantheon() == 1 && values.faith_rate_change == 77 &&
              values.beliefs_earned == 2 && values.holy_city == PlotCoord{-3, 9} &&
              values.belief_yields.at(0).district == 0 &&
              values.worship_modifiers.at(0).percent == (v >= 9 ? 15 : 55) &&
              values.building_discount == (v >= 9 ? 11 : 0) && values.spread_distance == 13 &&
              values.combat_loss == (v >= 11 ? 14 : 0) && values.launched_inquisition == -15 &&
              values.all_follower_beliefs == (v >= 3) &&
              values.majority_founder_belief == (v >= 10) &&
              values.faith_per_peaceful_founder == (v >= 7 ? 17 : 0), "faith, beliefs and inquisition versions");
        check(values.faith_harvest == (v >= 6 ? 18 : 0) &&
              values.faith_chop == (v >= 6 ? 19 : 0) &&
              values.faith_barbarian_plunder == (v >= 6 ? 20 : 0) &&
              values.adopts_ally_religions == (v >= 2 ? -21 : 0) &&
              p.AdoptsAllyFoundedReligions() == (v >= 2) &&
              values.ally_capital_as_holy_city == (v >= 2 ? 22 : 0) &&
              values.holy_sites_as_holy_cities == (v >= 13 ? 23 : 0) &&
              values.spread_modifier == (v >= 4 ? 24 : 0) &&
              values.spread_tech == (v >= 4 ? 0 : -1) &&
              values.tech_modifier == (v >= 4 ? 25 : 0) &&
              values.natural_wonder_relic == (v >= 8 ? 26 : 0) &&
              values.dispersal_faith == (v >= 12 ? 27 : 0) &&
              values.great_person_pressure == (v >= 18 ? 28 : 0), "spread and faith modifiers");
        check(f.player.WallAttackCount() == (v >= 19 ? 29 : 0) &&
              std::ranges::equal(p.WallAttackCountsByClass(), v >= 20 ? Ids{30, -31} : Ids{0, 0}) &&
              values.start_inquisition_charges == (v >= 15 ? 32 : -1) &&
              values.trade_destination == (v >= 17 ? 33 : 0) &&
              values.trade_origin == (v >= 17 ? -34 : 0) &&
              values.great_person_founder == (v >= 14 ? 0 : -1) &&
              std::ranges::equal(values.strength_by_religion, (v >= 16 ? Ids{35, 36, -37} : Ids{45})) &&
              p.has_spread_tech && p.archive_id == 193, "wall counters, trade pressure, founder, retained state");
        if (v == 20) {
            std::ostringstream out;
            f.religion.WriteReligion(out);
            check(out.str() == bytes, "religion v20 writer");
        }
    }
    Fixture f;
    constexpr Hash changed[]{promotions[1], 0xd1bb0032};
    f.religion.promotion_classes = changed;
    f.player.WallAttackCountsByClass().assign(2, 6);
    auto bytes = religion_wire(20);
    std::istringstream in(bytes);
    f.religion.ReadReligion(in);
    check(std::ranges::equal(f.player.WallAttackCountsByClass(), Ids{-31, 6}), "resize preserves missing class values");
    std::ostringstream out;
    f.player.WallAttackCountsByClass().clear();
    reject([&] { f.religion.WriteReligion(out); });
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream short_input(bytes.substr(0, i));
        reject([&] { f.religion.ReadReligion(short_input); });
    }
}

void points_entries() {
    Fixture f;
    auto& gp = f.gp;
    std::stringstream wire, expected;
    gp.WriteResourceModifier(wire, {1, 0, 0, -43});
    gp.WriteBoost(wire, {1, false, true});
    put(expected, 13, 1, classes[0], resource, -43, 13, classes[1], false, true);
    check(wire.str() == expected.str(), "raw yield ordinal followed by class and resource hashes");
    PlotYield::ResourceModifier modifier{};
    GreatPeople::GreatPersonEarnedBoost boost{};
    gp.ReadResourceModifier(wire, modifier);
    gp.ReadBoost(wire, boost);
    check(modifier.yield == 1 && modifier.person_class == 0 && modifier.resource == 0 && modifier.amount == -43 &&
          boost == GreatPeople::GreatPersonEarnedBoost{1, false, true}, "resource yield and earned boost fields");
    put(wire, 10, 0, true, 11, 0x77777777, true, false);
    gp.ReadBoost(wire, boost);
    check(boost.person_class == 0 && boost.tech_boost && boost.other_players, "v10 foreign boost default");
    gp.ReadBoost(wire, boost);
    check(boost.person_class == -1 && !boost.other_players && wire.peek() == EOF, "v11 foreign boost flag");
    reject([&] { gp.ReadResourceModifier(wire, modifier); });
    reject([&] { gp.ReadBoost(wire, boost); });
    reject([&] { gp.WriteResourceModifier(wire, modifier); });
    reject([&] { gp.WriteBoost(wire, boost); });
}

std::string points_wire(int v) {
    std::ostringstream out;
    put(out, v, 0, 2, classes[0], 31, classes[1], -12);
    if (v >= 8) put(out, 2, classes[0], 717, classes[1], 161);
    put(out, 2, classes[0], -45, classes[1], 16);
    if (v >= 2) put(out, 2);
    if (v >= 4) put(out, 146);
    if (v >= 9) put(out, true, false);
    if (v >= 5) put(out, 2, yields[0], 10, yields[1], -9);
    if (v >= 6) put(out, 2, classes[0], 22, classes[1], -18);
    if (v >= 7) put(out, 2, yields[0], 219, yields[1], -257);
    if (v >= 13) put(out, 2, 13, 0, classes[1], resource, 28, 13, 0, classes[1], resource, -3);
    if (v >= 10) {
        put(out, 1, v, classes[1], true);
        if (v >= 11) put(out, false);
    }
    if (v >= 12) put(out, 2, classes[0], classes[0]);
    return out.str();
}

void points_versions() {
    Test::ConstructionFixture world;
    Fixture f;
    Score::Eras scores;
    GameCore::Game::Eras eras{world.game, f.people, f.techs, world.culture, scores};
    GreatPeople::GreatGrants grants{world.grants, eras, f.definitions};
    f.people.grants = &grants;
    f.owner.government_percent = 9;
    int events = 0;
    f.people.points_changed = [&](auto...) { ++events; };
    f.people.report_points = [&](Id) { ++events; };
    const auto seed = f.gameplay.seed, calls = f.gameplay.calls, resets = f.gameplay.resets;
    auto& p = f.points;
    const auto archive = p.archive_id;
    for (int v = 13; v >= 1; --v) {
        p.archive_id = 123;
        f.plots.resource_modifiers.push_back({0, 0, 0, 111});
        p.SetGreatPersonClassNoPoints(1, true);
        p.AddGreatPersonEarnedBoost(0, false, true);
        const auto bytes = points_wire(v);
        std::istringstream in(bytes + "!");
        f.gp.ReadPoints(in);
        const int scale = v <= 2 ? 256 : 1;
        const int free = v >= 2 ? 2 : 0;
        check(in.get() == '!' && p.archive_id == archive && p.GetPlayer() == &f.owner &&
              p.GetFreeGreatPersonPoints() == free && p.GetPointsTotal(0) == 31 * scale + 256 * free &&
              p.GetPointsTotal(1) == -12 * scale + 256 * free && p.GetPointsEarnedThisTurn(1) == (v >= 8 ? 161 : 0) &&
              p.GetBonusPointsPerTurn(0) == -45 && p.GetPointsRefundPercent() == (v >= 4 ? 146 : 0),
              "points initialization, whole totals, Q8 values and unclamped refund");
        check(p.IsNoPatronageWith(1) == (v >= 9) && !p.IsNoPatronageWith(0) &&
              p.GetPatronageDiscountPercent(1) == (v >= 5 ? -9 : 0) &&
              p.GetBonusPointsPerTurnPercent(1) == (v >= 6 ? -9 : 9) &&
              p.GetYieldModifierPerEarnedGreatPerson(1) == (v >= 7 ? -257 : 0), "patronage and modifiers");
        check(f.plots.resource_source.lock()->size() == (v >= 13 ? 2u : 0u) &&
              f.plots.GetYieldChangePerEarnedGreatPersonClassOnResource(0, 1, 0) == (v >= 13 ? 25 : 0) &&
              p.earned_boosts.size() == (v >= 10 ? 1u : 0u) &&
              (v < 10 || p.earned_boosts[0] == GreatPeople::GreatPersonEarnedBoost{1, true, v == 10}) &&
              p.IsGreatPersonClassNoPoints(0) == (v >= 12) && !p.IsGreatPersonClassNoPoints(1),
              "shared resource state and versioned lists");
        if (v == 13) {
            std::ostringstream out;
            f.gp.WritePoints(out);
            check(out.str() == bytes, "points v13 writer preserves nested entries and duplicates");
            p.SetGreatPersonClassNoPoints(0, false);
            check(p.IsGreatPersonClassNoPoints(0), "second class block remains active");
        }
    }
    const auto bytes = points_wire(13);
    for (std::size_t i = 0; i < bytes.size(); ++i) {
        std::istringstream in(bytes.substr(0, i));
        reject([&] { f.gp.ReadPoints(in); });
    }
    check(!events && f.gameplay.seed == seed && f.gameplay.calls == calls && f.gameplay.resets == resets,
          "successful and short reads avoid gameplay signals and RNG");
}

void points_bindings() {
    Fixture f;
    auto& gp = f.gp;
    GameCore::Player::GreatPeoplePoints unattached{f.people};
    init::GreatPeoplePointsStream stream{unattached, f.owner, f.definitions};
    std::stringstream wire;
    stream.WritePoints(wire);
    Id version, owner;
    Read(wire, version);
    Read(wire, owner);
    check(version == 13 && owner == -1, "null parent sentinel");
    const auto bytes = points_wire(13);
    stream.classes = classes;
    stream.yields = yields;
    std::istringstream restored(bytes);
    stream.ReadPoints(restored);
    check(unattached.GetPlayer() == &f.owner && unattached.GetPointsTotal(0) == 543,
          "attach previously uninitialized component");

    std::istringstream mismatch(bytes);
    f.owner.id = 1;
    const auto old = f.points.archive_id;
    reject([&] { gp.ReadPoints(mismatch); });
    check(mismatch.tellg() == 8 && f.points.archive_id == old, "owner rejected before initialize");
    f.owner.id = 0;
    f.owner.plot_player = nullptr;
    std::istringstream missing(bytes);
    reject([&] { gp.ReadPoints(missing); });
    check(f.points.GetPointsTotal(0) == 543, "failure retains prior field writes");
    f.owner.plot_player = &f.plots;
    gp.classes = {};
    std::istringstream bad_defs(bytes);
    reject([&] { gp.ReadPoints(bad_defs); });
    reject([&] { gp.WritePoints(wire); });
    constexpr Hash changed[]{classes[1], 0x30000455};
    gp.classes = changed;
    std::istringstream unmapped(bytes);
    gp.ReadPoints(unmapped);
    check(f.points.GetPointsTotal(0) == 500 && f.points.GetPointsTotal(1) == 512 &&
          f.points.GetPointsEarnedThisTurn(1) == 0 && f.points.GetBonusPointsPerTurn(0) == 16 &&
          f.points.earned_boosts.at(0).person_class == 0 && f.points.IsGreatPersonClassNoPoints(-1) &&
          f.plots.GetYieldChangePerEarnedGreatPersonClassOnResource(0, 0, 0) == 25,
          "class remap skips unknown table keys, keeps unresolved list entries");
}

void player_body() {
    Test::ConstructionFixture host;
    host.game.InitializePlayerManager();
    auto& p = *host.game.AllocateInstance(0);
    p.game = &host.game;
    Fixture f;
    f.player.parent = &p;
    f.people.gameplay = &host.gameplay;
    host.gameplay.Initialize(7221);
    const auto seed = host.gameplay.seed, calls = host.gameplay.calls, resets = host.gameplay.resets;
    init::PlayerStream stream{host.config};
    GameCore::Player::Instance::Formations groups(0);
    GameCore::Player::Bonuses bonuses{p};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{groups, goodies, bonuses};
    records.religion_stream = &f.religion;
    records.great_people_points_stream = &f.gp;
    using Part = init::PlayerPart;
    const auto write = [](Part part, std::ostream& out, const auto&) {
        Write(out, part);
        return part != Part::religion && part != Part::great_people_points;
    };
    const auto read = [](Part part, std::istream& in, auto&) {
        Part actual;
        Read(in, actual);
        return part == actual && part != Part::religion && part != Part::great_people_points;
    };
    f.faith.players[0] = {1, 12777};
    f.player.Values().beliefs_earned = 5;
    f.points.SetBonusPointsPerTurn(1, 177);
    std::stringstream wire;
    stream.WritePlayer(wire, p, records, write);
    f.faith.players[0] = {};
    f.player.Values().beliefs_earned = 0;
    f.points.Reset();
    stream.ReadPlayer(wire, p, records, read);
    check(wire.peek() == EOF && f.faith.players[0].GetFaithBalance() == 12777 &&
          f.faith.players[0].GetPantheon() == 1 && f.player.Values().beliefs_earned == 5 &&
          f.points.GetBonusPointsPerTurn(1) == 177, "player component dispatch");
    std::stringstream bad;
    f.player.id = 1;
    reject([&] { stream.WritePlayer(bad, p, records, write); });
    f.player.id = 0;
    f.owner.id = 1;
    reject([&] { stream.ReadPlayer(bad, p, records, read); });
    check(bad.str().empty() && bad.good() && host.gameplay.seed == seed &&
          host.gameplay.calls == calls && host.gameplay.resets == resets, "preflight owner and gameplay RNG");
}

// The offline driver supplies catalogs followed by paired, owner-delimited
// components. Emit the two native records back to back for byte comparison.
void archived() {
    const auto rows = [] {
        Hash count;
        Read(std::cin, count);
        std::vector<Hash> values(count);
        for (auto& key : values) Read(std::cin, key);
        return values;
    };
    const auto b = rows(), d = rows(), i = rows(), p = rows(), c = rows(), y = rows();
    Fixture f;
    f.religion.beliefs = b;
    f.religion.districts.rows = d;
    f.religion.individuals = i;
    f.religion.promotion_classes = p;
    f.gp.classes = c;
    f.gp.yields = y;
    f.people.classes.resize(c.size());
    f.people.yield_count = y.size();
    while (std::cin.peek() != EOF) {
        Read(std::cin, f.player.id);
        f.owner.id = f.player.id;
        // Supply initialized prior state for the version 15 self-copy.
        f.player.Values().strength_by_religion.assign(25, 0);
        f.religion.ReadReligion(std::cin);
        f.gp.ReadPoints(std::cin);
        if (f.owner.id == 0)
            check(f.faith.players[0].GetFaithBalance() == 1023823 && f.points.GetPointsTotal(0) == 1455616,
                  "archived Q8 balances");
        if (f.owner.id == 1)
            check(f.player.Values().holy_city == PlotCoord{79, 14} &&
                  f.player.Values().worship_modifiers.size() == 3 &&
                  f.player.Values().belief_yields.at(0).kind == Kind::foreign_cities, "archived holy city and yields");
        f.religion.WriteReligion(std::cout);
        f.gp.WritePoints(std::cout);
    }
}
} // namespace

int main(int argc, char** argv) try {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") {
        archived();
        return 0;
    }
    enums();
    religion_entries();
    religion_versions();
    points_entries();
    points_versions();
    points_bindings();
    player_body();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
