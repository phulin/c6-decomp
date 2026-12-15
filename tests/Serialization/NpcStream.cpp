#include "DefinitionContext.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Culture.hpp"
#include "Serialization/NpcStream.hpp"
#include "Serialization/MessageStream.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

namespace GameCore::Definition {
struct RepositoryTest {
    template<class T>
    static void install(DefinitionCollectionWithTypeIndex<T>& rows, unsigned T::* member,
                        const std::vector<unsigned>& hashes) {
        rows.clear();
        for (auto hash : hashes) {
            auto row = std::make_unique<T>();
            row->SetCollectionIndex(rows.GetCount());
            row.get()->*member = hash;
            rows.push_back(std::move(row));
        }
    }

    static void setup(Repository& repo, std::istream* archive = nullptr) {
        auto keys = [&](unsigned base) {
            if (!archive) return std::vector<unsigned>{base, base + 1};
            unsigned size;
            Simulation::MessageStream::Read(*archive, size);
            if (size > 116) throw std::runtime_error("invalid test catalog");
            std::vector<unsigned> values(size);
            for (auto& value : values) Simulation::MessageStream::Read(*archive, value);
            return values;
        };
        install(repo.m_ImprovementDefinitions, &Improvement::m_ImprovementTypeHash, keys(0xc000));
        install(repo.m_BarbarianTribeNameDefinitions, &BarbarianTribeName::m_TribeNameTypeHash, keys(0xd000));
        install(repo.m_UnitDefinitions, &Unit::m_UnitTypeHash, keys(0xe000));
        install(repo.m_BuildingDefinitions, &Building::m_BuildingTypeHash, keys(0xf000));
        install(repo.m_TechnologyDefinitions, &Technology::hash, {0x80000005, 0x80000008});
    }

    static void reorder(Repository& repo) {
        install(repo.m_UnitDefinitions, &Unit::m_UnitTypeHash, {0xe001, 0xe000});
        install(repo.m_BuildingDefinitions, &Building::m_BuildingTypeHash, {0xf001, 0x9999, 0xf000});
    }
};
} // namespace GameCore::Definition

namespace {
using namespace Simulation;
using GameCore::Definition::RepositoryTest;
using Camps = GameCore::Barbarian::Manager;
using Cities = GameCore::FreeCities::Manager;
using Serialization::OStream;
using Serialization::IStream;

void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}

struct Fixture : Test::DefinitionContext {
    GameCore::Map::IInstance grid{10, 8, false, false};
    GameCore::AI::ValueManager rules{};
    GameCore::Map::Improvement::Yields world{grid, rules};
    std::vector<NpcUnitDefinition> units{{"one", {}, 11}, {"two", {}, 12}};
    NpcPlayer barbarians{63, world, units}, free{62, world, units};
    NpcGame services;
    Camps camps;
    Cities cities;
    int subscriptions = 0;

    explicit Fixture(std::istream* archive = nullptr) {
        context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
        RepositoryTest::setup(*context.m_pkDefinitions, archive);
        services.subscribe = [&](auto, auto) {
            ++subscriptions;
            return NpcGame::Handle{};
        };
        services.resolve_player = [&](int id) {
            return id == 63 ? &barbarians : id == 62 ? &free : nullptr;
        };
        camps.game = cities.game = &services;
        gameplay.Initialize(1);
    }
};

void archive() {
    Fixture f(&std::cin);
    IStream in{std::cin, f.rules, {}};
    in >> f.camps >> f.cities;
    check(std::cin.peek() == EOF && f.camps.tribes.size() == 197 && f.camps.num_camps == 3 &&
          f.camps.desired_camps == 51 && f.camps.total_camps_placed == 197 && f.cities.cities.size() == 55,
          "archived NPC populations");
    int alive = 0, units = 0, walls = 0, trees = 0;
    for (const auto& city : f.cities.cities) {
        check(city.parent == &f.free && city.buildable_units.size() == 116 && city.buildable_walls.size() == 109,
              "archived player or mask extents");
        alive += city.alive;
        units += std::ranges::count(city.buildable_units, true);
        walls += std::ranges::count(city.buildable_walls, true);
        trees += city.retaliation_tree != UINT32_MAX;
    }
    check(alive == 15 && units == 807 && walls == 27 && trees == 8 &&
          f.cities.cities[21].retaliation_target == 2 && f.cities.cities[21].retaliation_tree == 4259874 &&
          std::ranges::count_if(f.camps.tribes, [](const auto& t) { return t.IsAlive(); }) == 3,
          "archived free city masks, retaliation and living tribes");
    OStream out{std::cout, f.rules, {}};
    out << f.camps << f.cities;
}

void malformed(Fixture& f, const std::string& bytes) {
    auto reject = [&](const std::string& bad) {
        std::istringstream input(bad);
        IStream in{input, f.rules, {}};
        Camps camps;
        Cities cities;
        camps.game = cities.game = &f.services;
        try { in >> camps >> cities; }
        catch (const std::runtime_error&) { return; }
        catch (const std::invalid_argument&) { return; }
        throw std::runtime_error("accepted malformed NPC record");
    };
    for (std::size_t i = 0; i < bytes.size(); ++i) reject(bytes.substr(0, i));
    for (auto offset : {0, 4, 29, 41, 45, 49}) {
        auto bad = bytes;
        bad.replace(offset, 4, 4, char(0xff));
        reject(bad);
    }
}

void roundtrip() {
    Fixture f;
    auto& m = f.camps;
    m.player = &f.barbarians;
    m.desired_camps = m.num_camps = 1;
    m.total_camps_placed = 4;
    m.improvement = 1;
    m.control_priority = 6;
    m.allowed_raid_turn = {47, -17};
    m.previous_camps.emplace_back(63);
    m.clan_state.unique_claims.emplace_back(GameCore::UnitTypes{1}, 0, 8);
    m.clan_state.m_iUniqueUnitClaimCounter = 7;
    auto& tribe = m.tribes.emplace_back();
    tribe.player = m.player;
    tribe.index = 0;
    tribe.name = 1;
    tribe.alive = true;
    tribe.camp = {3, 4};
    tribe.local_food = 77;
    tribe.rampage_target = 5;
    tribe.needed = {"SCOUT", "SIEGE"};
    tribe.turns_since_spawn = 13;
    tribe.scouting_tree = 15;
    tribe.attack_tree = 16;
    tribe.raiding_tree = 17;
    tribe.scouted = {{1, 0x33330044}};
    tribe.raided = {{2, 78}};
    tribe.last_raid = 80;
    tribe.incited_against = 6;
    tribe.other.SetVariant(0x678abc, true);
    tribe.clan_techs = {1, 0};
    tribe.bribes = {0, 5, -1};
    tribe.conversion = 17;
    tribe.incite_targets = {{3, 89}, {0, -5}};
    auto& stats = tribe.stats.emplace_back();
    stats.counts = {1, 2, 3, 4, 5};
    stats.last_turns = {8, 9, 10, 11, 12};
    stats.hired = {GameCore::UnitTypes{0}, GameCore::UnitTypes{1}};
    f.cities.player = &f.free;
    auto& city = f.cities.cities.emplace_back();
    city.parent = &f.free;
    city.index = 0;
    city.alive = true;
    city.location = {5, 2};
    city.retaliation_tree = 97;
    city.retaliation_target = 1;
    city.urban_defenses = 200;
    city.turns_since_unit = 4;
    city.buildable_units = {true, false};
    city.buildable_walls = {false, true};

    std::stringstream bytes;
    OStream out{bytes, f.rules, {}};
    out << m;
    const auto city_start = std::size_t(bytes.tellp());
    out << f.cities;
    Camps restored;
    Cities liberated;
    restored.game = liberated.game = &f.services;
    IStream in{bytes, f.rules, {}};
    in >> restored >> liberated;
    restored.InitializePostLoad();
    auto& t = restored.tribes.at(0);
    auto& c = liberated.cities.at(0);
    check(restored.player == m.player && t.player == m.player && liberated.player == city.parent &&
          c.parent == city.parent && f.subscriptions == 15 && !f.gameplay.calls, "players and signals before RNG");
    check(restored.previous_camps.at(0).GetPlotIndex() == 63 && restored.improvement == 1 &&
          restored.allowed_raid_turn == m.allowed_raid_turn && restored.GetClansManager()->m_iUniqueUnitClaimCounter == 7 &&
          restored.GetClansManager()->unique_claims[0].m_eUnitType == GameCore::UnitTypes{1},
          "camp locations, throttle and claims");
    check(t.name == 1 && t.needed == tribe.needed && t.last_raid == 80 && t.incited_against == 6 &&
          t.scouted[0].id == 0x33330044 && t.raided[0].owner == 2 && !t.local_food &&
          t.other.GetVariant(0x678abc).AsInt() && t.clan_techs == tribe.clan_techs && t.bribes == tribe.bribes &&
          t.stats[0].counts == stats.counts && t.stats[0].last_turns == stats.last_turns &&
          t.stats[0].hired == stats.hired && t.incite_targets == tribe.incite_targets, "tribe and clan state");
    check(c.buildable_units == city.buildable_units && c.buildable_walls == city.buildable_walls &&
          c.retaliation_tree == 97 && c.retaliation_target == 1 && c.urban_defenses == 200, "free city state");
    std::ostringstream saved;
    OStream again{saved, f.rules, {}};
    again << restored << liberated;
    check(saved.str() == bytes.str(), "NPC wire round trip");
    auto techs = GameCore::Game::Techs::CreateComponent();
    auto civics = GameCore::Game::Culture::CreateComponent();
    GameCore::Player::Techs owned{*techs};
    GameCore::Player::Culture culture{*civics};
    NpcKnowledge knowledge{*techs, *civics, owned, culture};
    restored.knowledge = &knowledge;
    for (auto& plot : f.world.plots) plot.owner = 1;
    f.free.tree_exists = f.barbarians.tree_exists = [](unsigned id) { return id != 15; };
    liberated.city_at = [](PlotCoord) -> FreeCitySite* { return nullptr; };
    restored.DoTurnActivate(6, true, f.gameplay);
    liberated.DoTurnActivate(4, true, f.gameplay);
    check(t.local_food == 1 && t.turns_since_spawn == 14 && t.scouting_tree == UINT32_MAX && t.attack_tree == 16 &&
          !c.turns_since_unit && c.retaliation_tree == 97 && f.gameplay.calls == 1 && f.gameplay.seed == 1103527590,
          "restored activation recalculates local food, refreshes trees and draws one free city unit class");
    RepositoryTest::reorder(*f.context.m_pkDefinitions);
    bytes.seekg(0);
    Camps remapped;
    Cities adjusted;
    remapped.game = adjusted.game = &f.services;
    in >> remapped >> adjusted;
    check(adjusted.cities[0].buildable_units == std::vector<bool>{false, true} &&
          adjusted.cities[0].buildable_walls == std::vector<bool>{true, false, false} &&
          remapped.tribes[0].stats[0].hired[0] == GameCore::UnitTypes{1} &&
          remapped.clan_state.unique_claims[0].m_eUnitType == GameCore::UnitTypes{0}, "definition hash remap");
    // A removed unit is still consumed. A repeated known key replaces the previous flag.
    auto duplicate = bytes.str().substr(city_start);
    const auto masks = 16 + 37;
    duplicate[masks] = 4;
    duplicate.insert(masks + 14, std::string("\x56\x34\x12\x89\1\0\xe0\0\0\0", 10));
    std::istringstream altered(duplicate);
    IStream input{altered, f.rules, {}};
    Cities extra;
    extra.game = &f.services;
    input >> extra;
    check(altered.peek() == EOF && extra.cities[0].buildable_units == std::vector<bool>{false, false} &&
          extra.cities[0].buildable_walls == adjusted.cities[0].buildable_walls, "unknown and repeated mask keys");
    malformed(f, bytes.str());
}
} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string_view(argv[1]) == "--archive") archive();
    else roundtrip();
}
