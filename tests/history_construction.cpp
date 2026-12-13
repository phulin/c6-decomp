#include "c6/history_construction.hpp"

#include "c6/capabilities.hpp"
#include "c6/city_transfer.hpp"
#include "c6/culture_operations.hpp"
#include "c6/district_placement.hpp"
#include "c6/eras.hpp"
#include "c6/monopolies.hpp"
#include "c6/player_events.hpp"
#include "c6/project_definitions.hpp"
#include "c6/relation_requirements.hpp"
#include "c6/relations.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"
#include "construction_fixture.hpp"

#include <iostream>
#include <stdexcept>

namespace {
using namespace c6;
using namespace c6::history;
namespace init = c6::initialization;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Fixture : test::ConstructionFixture {
    great_people::GreatPeople people;
    score::Eras scores;
    eras::GameEras ages{game, people, techs, culture, scores};
    capabilities::Manager caps;
    TrainingDistricts districts{map, {}};
    teleport_operations::World lookup{world, districts};
    diplomacy::DiplomaticRelations relations{2};
    requirements::RelationQueries queries{relations, processor.turn, {}, {}};
    Manager history{ages, lookup, queries};
    const std::vector<Moment>& list = history.GetMomentList();
    init::GameSignals& signals = game.GetSignals();

    Fixture() {
        game.allocation = {1, 0};
        for (Id id : game.allocation) {
            game.players[id].id = id;
            game.players[id].ever_alive = true;
            config.slots[id].level = init::major;
            processor.players[id].valid = processor.players[id].alive = true;
        }
        game.InitializeLists();
        config.eras = {{100, 0}};
        ages.Reset();
        people.current_era = 0;
        caps.Initialize(capabilities::Rules{{capability, subscription_capability}});
        game.capability_manager = &caps;
        signals.build = &builder;
        gameplay.Initialize(541);
        map_rng.Initialize(102);
        city.name = "North";
    }
    void define(std::initializer_list<Hash> types) {
        for (auto type : types) history.definitions[type].era_score = 1;
    }
    void verify_rng() const {
        check(!gameplay.calls && gameplay.seed == 541 && !map_rng.calls && map_rng.seed == 102,
              "construction moment changed RNG");
    }
};

void monopoly() {
    Fixture f;
    f.define({0x7c499bd1, 0x0f4a6687});
    ResourceMonopolyGained dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.resource_monopoly_gained.Empty(), "detached monopoly initialization");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.resource_monopoly_gained.Empty(), "monopoly subscription");
    dispatch.OnSignal(-1, 0);
    dispatch.OnSignal(0, -1);
    check(f.list.empty(), "invalid monopoly");
    city_transfer::World transfers{f.cities};
    monopolies::Manager economics;
    economics.world = &f.builder;
    economics.cities = &transfers;
    economics.capability = [](Hash) { return true; };
    economics.allowance = [](Id, Hash) { return 1; };
    f.defs.resources[0].class_hash = 0xa9f06a65;
    f.builder.definitions.resize(1);
    f.builder.definitions[0].resources = {{0}};
    f.game.players[0].city_order = {42};
    f.cities.plots[f.p->index].purchased = f.city.key;
    f.plot.resource = f.plot.improvement = 0;
    f.tile.resource_count = 1;
    std::vector<Id> holders;
    const auto release = f.signals.resource_monopoly_gained.Subscribe([&](Id player, Id type) {
        check(player == 0 && type == 0, "monopoly producer signal");
        holders.push_back(economics.GetResourceMonopolyPlayer(type));
    });
    economics.Reset();
    economics.map_resources[0] = 1;
    economics.RecalculateValues();
    check(f.list.size() == 1 && f.list[0].type == 0x7c499bd1 && f.list[0].actor == 0 &&
          !f.list[0].location.IsValid() && f.list[0].GetExtraData(0x3bda8bb9) == 0,
          "first monopoly from live count");
    f.tile.resource_count = 0;
    economics.RecalculateValues();
    release();
    check(holders == std::vector<Id>{0, -1}, "gain and clear signal after holder changes");
    dispatch.OnSignal(0, 1);
    dispatch.OnSignal(1, 1);
    dispatch.OnSignal(1, 0);
    check(!economics.IsResourceMonopoly(0) && f.list.size() == 2 && f.list[1].type == 0x0f4a6687 &&
          f.list[1].actor == 1 && f.list[1].GetExtraData(0x3bda8bb9) == 1, "one monopoly award per player");
    f.history.UnsubscribeFromSignals();
    check(f.signals.resource_monopoly_gained.Empty(), "disconnect monopoly");
    f.verify_rng();
}

void parks() {
    Fixture f;
    f.define({0x41fc35d4, 0x9b99cf7d});
    NationalParkCreatedDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.park_constructed.Empty(), "detached park initialization");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.park_constructed.Empty(), "park subscription");
    dispatch.OnSignal(-1, {1, 1});
    dispatch.OnSignal(0, PlotCoord::Default());
    check(f.list.empty(), "invalid park");
    culture_operations::NationalParks parks{f.builder};
    parks.DesignatePark(0, f.p->location);
    dispatch.OnSignal(0, {2, 2});
    dispatch.OnSignal(1, {3, 3});
    check(f.list.size() == 3 && f.list[0].type == 0x41fc35d4 && f.list[0].location == f.p->location &&
          f.list[0].extra.empty() && f.list[1].type == 0x9b99cf7d && f.list[1].actor == 0 &&
          f.list[2].type == 0x9b99cf7d && f.list[2].actor == 1, "all parks after the world first");
    check(f.scores.GetPlayerCurrentScore(0) == 2 && f.scores.GetPlayerCurrentScore(1) == 1,
          "park scores use acting player");
    f.history.UnsubscribeFromSignals();
    check(f.signals.park_constructed.Empty(), "disconnect park");
    f.verify_rng();
}

void project_definitions() {
    Fixture f;
    constexpr Hash high = 0xf0011234;
    const ProjectDefinition rows[] = {
        {.type = "ALIAS", .hash = high}, {.hash = 1, .present = false}, {.hash = 1},
        {.hash = high}, {.type = "SYNTHETIC"}, {.hash = 22, .present = false}, {.hash = 17}
    };
    const ProjectDefinitions definitions(rows);
    check(ProjectDefinitions::At(rows, 6) == &rows[6] && !ProjectDefinitions::At(rows, 1) &&
          !ProjectDefinitions::At(rows, 7) && !ProjectDefinitions::At(rows, UINT32_MAX),
          "direct row bounds and empty slots");
    check(definitions.Find(2) == &rows[2] && !definitions.Find(1) && !definitions.Find(22) &&
          !definitions.Find(100) && definitions.Find(high) == &rows[0] && definitions.Find(17) == &rows[6],
          "direct index takes precedence over hash, then first equal hash");
    check(definitions.FindIndex(0u) == 0 && definitions.FindIndex(high) == 0 &&
          definitions.FindIndex(1u) == -1 && definitions.FindIndex(100u) == -1,
          "numeric project lookup preserves collection order");
    check(definitions.FindIndex("ALIAS") == -1 && definitions.FindIndex("SYNTHETIC") == 4 &&
          definitions.FindIndex("MISSING") == -1, "type lookup uses the hash index");
    ProjectStats stats{std::vector<Id>(std::size(rows))};
    ProjectProduction work{rows, stats};
    f.queue.effects.projects = &work;
    CityOperationManager operations{f.processor, 0};
    BuildRequest request;
    check(operations.build.MakeRequest(f.queue, f.map, {{0xa803a54b, high}}, request) &&
          request.parameters->GetProjectType() == 0 &&
          !operations.build.MakeRequest(f.queue, f.map, {{0xa803a54b, 1}}, request),
          "project order resolves a hash and rejects an empty slot");
    f.queue.entries = {{{ProductionKind::project, 1}}};
    f.queue.projects_q8 = {0, 512};
    BuildProgressStatus status;
    check(!f.queue.CanAdvance(1) && f.queue.GetProjectProductionCost(1) == -1 &&
          !f.queue.CheckIfProjectFinished({}, status) && !status.finished && status.cost == -1 &&
          f.queue.Front() && f.queue.projects_q8[1] == 512 && !stats.GetNumProjectsAdvanced(1),
          "an absent definition cannot advance or finish");
    f.verify_rng();
}

void projects() {
    Fixture f;
    constexpr Hash world[] = {0x29ef36a2, 0x8df27a48, 0xa1c27ccd, 0xd539c8d1};
    constexpr Hash personal[] = {0x1f577b4e, 0x5a3fd253, 0x8787dc28, 0x709d62a2};
    for (int i = 0; i < 4; ++i) f.define({world[i], personal[i]});
    ProjectCompletedMomentDispatcher dispatch{{f.history}};
    check(dispatch.Initialize() && f.signals.project_completed.Empty(), "no project definitions");
    ProjectDefinition defs[7]{};
    defs[0].type = "PROJECT_LAUNCH_EARTH_SATELLITE";
    defs[0].hash = 777;
    defs[1].type = "PROJECT_LAUNCH_EARTH_SATELLITE";
    defs[1].present = false;
    f.people.projects = defs;
    check(dispatch.Initialize() && f.signals.project_completed.Empty() &&
          dispatch.projects == std::array{-1, -1, -1, -1, -1, -1}, "missing and mismatched project hashes");
    defs[1].present = true;
    defs[2].type = "PROJECT_LAUNCH_MOON_LANDING";
    defs[3].hash = init::MakeHash("PROJECT_LAUNCH_MARS_BASE");
    defs[4].type = "PROJECT_LAUNCH_EXOPLANET_EXPEDITION";
    defs[5].type = "PROJECT_MANHATTAN_PROJECT";
    defs[6].type = "PROJECT_OPERATION_IVY";
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.project_completed.Empty(), "detached project initialization");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.project_completed.Empty() &&
          dispatch.projects == std::array{5, 6, 1, 2, 3, 4}, "all six project indices");
    city_transfer::World transfers{f.cities};
    city_transfer::Player first{transfers, 0}, second{transfers, 1};
    city_transfer::Roster owner{first}, other{second};
    congress::Player a, b;
    stats::Stats current{owner.grants.treasury, a}, previous{other.grants.treasury, b};
    owner.grants.statistics = &current;
    other.grants.statistics = &previous;
    current.projects.counts.resize(7);
    previous.projects.counts.resize(7);
    f.processor.players[1].alive = false;
    f.game.InitializeLists();
    f.city.districts.world = &f.cities;
    ProjectProduction work{defs, current.projects};
    f.queue.effects.projects = &work;
    dispatch.OnProjectCompleted(&f.city, 1);
    dispatch.OnProjectCompleted(nullptr, 2);
    dispatch.OnProjectCompleted(&f.city, -1);
    check(!f.queue.PostCreateProject(-1) && !f.queue.PostCreateProject(7) &&
          f.queue.PostCreateProject(0) && f.list.empty(), "zero completions and unknown projects");
    std::string order;
    work.player_signal = [&](Id) { order += 'P'; };
    const auto release = f.signals.moment_recorded.Subscribe([&](Id, Hash, Id) { order += 'M'; });
    work.game_signal = [&](Id) { order += 'G'; };
    for (Id i = 1; i <= 4; ++i) {
        order.clear();
        check(f.queue.PostCreateProject(i) && f.list.size() == std::size_t(i) &&
              f.list.back().type == world[i - 1] && !f.list.back().location.IsValid() &&
              f.list.back().GetExtraData(0x6305dd79) == i, "first space completion after stats");
        check(f.queue.PostCreateProject(i) && f.list.size() == std::size_t(i), "repeat space completion");
        check(order == "PMGPG", "player signal, moment, game observer and no repeat moment");
    }
    release();
    f.history.Reset();
    current.projects.counts[1] = 1;
    other.grants.statistics = nullptr;
    dispatch.OnProjectCompleted(&f.city, 0);
    bool missing_stats = false;
    try {
        dispatch.OnProjectCompleted(&f.city, 1);
    } catch (const std::logic_error&) {
        missing_stats = true;
    }
    check(missing_stats && f.list.empty(), "a missing rival history cannot establish a world first");
    other.grants.statistics = &previous;
    dispatch.OnProjectCompleted(&f.city, 1);
    check(f.list.size() == 1 && f.list[0].type == world[0] && f.list[0].actor == 0 &&
          f.list[0].extra == decltype(Moment::extra){{0x6305dd79, 1}},
          "world first with the owner as the only finisher");
    f.history.Reset();
    for (Id i = 1; i <= 4; ++i) {
        current.projects.counts[i] = 1;
        previous.projects.counts[i] = 2;
        dispatch.OnProjectCompleted(&f.city, i);
        check(f.list.size() == std::size_t(i) && f.list.back().type == personal[i - 1] &&
              f.list.back().actor == 0, "previously alive rival has completed this project");
    }
    constexpr Hash additional[] = {0x92c7dd38, 0x7bd92320};
    f.define({additional[0], additional[1]});
    for (Id rival : {0, 1}) {
        f.history.Reset();
        for (Id i : {5, 6}) {
            current.projects.counts[i] = 0;
            previous.projects.counts[i] = rival;
            check(f.queue.PostCreateProject(i) && f.list.size() == std::size_t(i - 4) &&
                  f.list.back().type == additional[i - 5] && f.list.back().GetExtraData(0x6305dd79) == i,
                  "first personal project completion regardless of rival order");
            check(f.queue.PostCreateProject(i) && f.list.size() == std::size_t(i - 4),
                  "personal project history ignores repeat completions");
        }
    }
    f.history.Reset();
    f.game.players[0].ever_alive = false;
    f.game.InitializeLists();
    dispatch.OnProjectCompleted(&f.city, 2);
    check(f.list.empty(), "actor absent from ever-alive order");
    f.history.UnsubscribeFromSignals();
    check(f.signals.project_completed.Empty(), "disconnect project");
    f.verify_rng();
}

void project_queue_history() {
    Fixture f;
    const Hash satellite = init::MakeHash("PROJECT_LAUNCH_EARTH_SATELLITE");
    const Hash group = init::MakeHash("launches");
    const ProjectRequirement prerequisite[] = {{0, 1}};
    const ProjectDefinition rows[] = {
        {.hash = satellite, .cost_group = "launches", .cost = 2, .model = 8, .parameter = 3, .player_limit = 1},
        {.type = "PROJECT_LAUNCH_MOON_LANDING", .cost = 7, .prerequisites = prerequisite}
    };
    f.people.projects = rows;
    f.define({0x29ef36a2, 0x1f577b4e, 0x8df27a48});
    city_transfer::World transfers{f.cities};
    city_transfer::Player first{transfers, 0}, second{transfers, 1};
    city_transfer::Roster a{first}, b{second};
    congress::Player congress_a, congress_b;
    stats::Stats leader{.treasury = a.grants.treasury, .congress = congress_a, .project_count = 2};
    stats::Stats rival{.treasury = b.grants.treasury, .congress = congress_b, .project_count = 2};
    a.grants.statistics = &leader;
    b.grants.statistics = &rival;
    auto& player = f.game.players[0];
    player.events = std::make_shared<init::EventManager>(&player);
    auto& rival_city = f.cities.players[1].cities.try_emplace(90, WorkerCityID{1, 90}, b.grants.religion).first->second;
    ProjectStats standalone{{0, 0}, {{group, 99}}};
    ProjectProduction work{rows, standalone};
    for (auto* city : {&f.city, &rival_city}) {
        city->districts.world = &f.cities;
        city->queue.Reset({0, 0, 0, 2, 0});
        city->queue.effects.projects = &work;
    }
    f.history.SubscribeToSignals();
    player.EditDynamicProperties()[group].Set(-1);
    check(f.queue.GetProjectProductionCost(0) == 2, "nonpositive group count preserves base cost");
    player.EditDynamicProperties()[group].Set(2);
    std::string order;
    const auto release_player = player.EditEvents()->local.project_advanced.Subscribe([&](Id project, Hash city) {
        check(project == 0 && city == 42 && leader.projects.GetNumProjectsAdvanced(0) == 1 &&
              player.GetDynamicProperties().at(group).AsInt() == 3 && f.queue.IsEmpty() &&
              f.queue.previous_type_hash == satellite && f.list.empty(),
              "player listener sees cleared queue, owner stats and group before history");
        order += 'P';
    });
    const auto release_game = f.signals.project_completed.Subscribe([&](const found_city::Record* city, Id project) {
        check(project == 0 && !f.list.empty() && f.list.back().actor == city->GetOwner() &&
              f.list.back().GetExtraData(0x6305dd79) == 0 &&
              f.scores.GetPlayerCurrentScore(city->GetOwner()) == 1,
              "game listener after history sees correct player score");
        order += 'G';
    });
    CityOperationManager operations{f.processor, 0};
    BuildRequest request;
    auto& build = operations.build;
    check(build.MakeProject(1, request) && !build.Start(f.queue, request) && f.queue.IsEmpty() &&
          !f.queue.CanAdvance(1) && f.list.empty(), "prior launch required");
    check(f.queue.GetProjectProductionCost(0) == 8 && rival_city.queue.GetProjectProductionCost(0) == 2 &&
          !f.game.players[1].GetDynamicProperties().contains(group), "read-only group cost follows owner");
    check(build.MakeRequest(f.queue, f.map, {{0xa803a54b, satellite}}, request) && build.Start(f.queue, request) &&
          !f.queue.AddProgress({}, 2047) && f.queue.projects_q8[0] == 2047 && f.list.empty() &&
          !leader.projects.GetNumProjectsAdvanced(0) && order.empty(), "unfinished launch leaves history alone");
    check(f.queue.AddProgress({}, 1) && order == "PG" && f.list.size() == 1 &&
          f.list[0].type == 0x29ef36a2 && !f.queue.CanAdvance(0) && f.queue.CanAdvance(1) &&
          f.queue.GetProjectProductionCost(0) == 11, "completion unlocks the next project and raises cost");
    check(!build.Start(f.queue, request) && f.queue.IsEmpty() && order == "PG" &&
          f.scores.GetPlayerCurrentScore(0) == 1 && leader.projects.GetNumProjectsAdvanced(0) == 1,
          "repeat order hits live player limit without a second award");
    f.processor.players[0].alive = false;
    f.game.InitializeLists();
    CityOperationManager rival_operations{f.processor, 1};
    check(rival_city.queue.CanAdvance(0) && !rival_city.queue.CanAdvance(1) &&
          rival_operations.build.Start(rival_city.queue, request) && rival_city.queue.AddProgress({}, 512) &&
          order == "PGG" && f.list.size() == 2 && f.list[1].type == 0x1f577b4e && f.list[1].actor == 1 &&
          rival.projects.GetNumProjectsAdvanced(0) == 1 &&
          f.game.players[1].GetDynamicProperties().at(group).AsInt() == 1 &&
          player.GetDynamicProperties().at(group).AsInt() == 3, "eliminated leader still precludes a world first");
    check(standalone.groups.at(group) == 99 && !standalone.GetNumProjectsAdvanced(0) &&
          leader.projects.groups.empty() && rival.projects.groups.empty(), "no duplicate statistics or group writes");
    release_game();
    release_player();
    f.history.UnsubscribeFromSignals();
    f.verify_rng();
}

void districts() {
    Fixture f;
    constexpr Hash adjacency[] = {0x675dbc7a, 0x7369db2b, 0xdd68b623, 0xfff1742e, 0x6a0af64d, 0xd286dae5};
    constexpr Id minimum[] = {3, 4, 4, 3, 4, 3};
    constexpr Id yield[] = {3, 2, 2, 5, 1, 4};
    constexpr const char* names[] = {"DISTRICT_CAMPUS", "DISTRICT_COMMERCIAL_HUB", "DISTRICT_HARBOR",
        "DISTRICT_HOLY_SITE", "DISTRICT_INDUSTRIAL_ZONE", "DISTRICT_THEATER",
        "DISTRICT_NEIGHBORHOOD", "DISTRICT_CANAL"};
    for (Hash hash : adjacency) f.define({hash});
    f.define({0x0ee0af24, 0x9e852eed, 0x21bc8721, 0x47cb51a0});
    f.defs.districts = {{plot_yield::city_center}};
    for (auto name : names) f.defs.districts.push_back({init::MakeHash(name)});
    ZoningDefinition defs[9]{};
    init::DistrictTraits::Row traits[9]{};
    traits[1].trait = traits[2].trait = 8;
    const Id owned[] = {7, 8};
    f.history.traits[0].civilization = owned;
    f.signals.districts = defs;
    f.signals.district_traits = traits;
    DistrictConstructedMomentDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.district_constructed.Empty(), "detached district initialization");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.district_constructed.Empty() &&
          dispatch.districts == std::array{1, 2, 3, 4, 5, 6, 7, 8}, "district indices");
    district_placement::World sites{f.world, defs};
    district_placement::Placed placed{f.yields, *f.p, 0};
    auto& d = placed.work;
    d.SetCity(f.city);
    d.SetLocation(f.map, 6, 6);
    dispatch.OnDistrictConstructed(nullptr, true);
    dispatch.OnDistrictConstructed(&d, true);
    d.SetType(1);
    d.SetComplete(true, false, &sites);
    dispatch.OnDistrictConstructed(&d, true);
    f.history.traits[0].leader = std::span<const Id>{};
    defs[1].present = false;
    dispatch.OnDistrictConstructed(&d, true);
    check(f.list.empty(), "invalid definition, missing leader, silent construction");
    defs[1].present = true;
    placed.yields.ChangeBaseYieldChange(3, 3);
    d.SetComplete(true, true, &sites);
    check(f.list.size() == 2 && f.list[0].type == 0x0ee0af24 && f.list[1].type == adjacency[0] &&
          f.list[0].city_name == "North" && f.list[1].city_name == "North" &&
          f.list[0].GetExtraData(0xb68a2b28) == 1 && f.list[1].location == f.p->location,
          "unique district precedes adjacency award");
    dispatch.OnDistrictConstructed(&d, true);
    d.SetType(2);
    dispatch.OnDistrictConstructed(&d, true);
    check(f.list.size() == 3 && f.list.back().type == 0x0ee0af24 &&
          f.list.back().GetExtraData(0xb68a2b28) == 2, "unique per district type");
    f.history.Reset();
    f.history.traits[0] = {};
    placed.yields.ChangeBaseYieldChange(3, -3);
    for (Id i = 0; i < 6; ++i) {
        d.SetType(i + 1);
        placed.yields.ChangeBaseYieldChange(yield[i], minimum[i] - 1);
        placed.yields.ChangeAdjacencyYieldModifier(yield[i], 100);
        dispatch.OnDistrictConstructed(&d, true);
        check(f.list.size() == std::size_t(i), "adjacency ignores modifiers");
        placed.yields.ChangeBaseYieldChange(yield[i], 1);
        dispatch.OnDistrictConstructed(&d, true);
        dispatch.OnDistrictConstructed(&d, true);
        check(f.list.size() == std::size_t(i + 1) && f.list.back().type == adjacency[i] &&
              f.list.back().GetExtraData(0xb68a2b28) == i + 1, "adjacency threshold and repeat");
        placed.yields.ChangeBaseYieldChange(yield[i], -minimum[i]);
    }
    for (Id player : {0, 1}) {
        f.plot.owner = player;
        for (Id type : {7, 7, 8, 8}) {
            d.SetType(type);
            dispatch.OnDistrictConstructed(&d, true);
        }
    }
    check(f.list.size() == 10 && f.list[6].type == 0x9e852eed && f.list[7].type == 0x47cb51a0 &&
          f.list[8].type == 0x21bc8721 && f.list[9].type == 0x47cb51a0 && f.list[9].actor == 1 &&
          f.list[9].city_name.empty(), "neighborhood and canal per owner");
    f.history.UnsubscribeFromSignals();
    check(f.signals.district_constructed.Empty(), "disconnect district");
    f.verify_rng();
}

void improvements() {
    Fixture f;
    f.define({0x72f5bd20, 0xd2b63f0d, 0xd9ebdae2, 0x8e32c7f4, 0xe43edfed, 0xeb9d972e,
              0xa23b6cb2, 0x5a4512e7, 0xc0690881, 0x9463a5fd, 0x8cfaa979, 0x1a433746});
    constexpr const char* names[] = {"IMPROVEMENT_BEACH_RESORT", "IMPROVEMENT_MOUNTAIN_TUNNEL",
        "IMPROVEMENT_GEOTHERMAL_PLANT", "IMPROVEMENT_SOLAR_FARM", "IMPROVEMENT_WIND_FARM",
        "IMPROVEMENT_OFFSHORE_WIND_FARM", "IMPROVEMENT_INDUSTRY", "IMPROVEMENT_CORPORATION"};
    f.defs.improvements = {{77}};
    for (auto name : names) f.defs.improvements.push_back({init::MakeHash(name)});
    f.builder.definitions.resize(9);
    f.builder.definitions[0].trait = f.builder.definitions[1].trait = 9;
    const Id owned[] = {9};
    f.history.traits[0].civilization = std::span<const Id>{};
    f.history.traits[0].leader = owned;
    f.defs.yields.resize(3);
    f.yields.features.changes[f.p->index] = {-2, 0, 1};
    ImprovementConstructedMomentDispatcher dispatch{{f.history}};
    f.game.game_attached = false;
    check(dispatch.Initialize() && f.signals.improvement_constructed.Empty(), "detached improvement initialization");
    f.game.game_attached = true;
    check(dispatch.Initialize() && !f.signals.improvement_constructed.Empty() &&
          dispatch.improvements == std::array{1, 2, 3, 4, 5, 6, 7, 8}, "improvement indices");
    const auto build = [&](Id type) { dispatch.OnImprovementConstructed(f.p, {type, 1, -1, false}); };
    auto& owner = f.cities.plots[f.p->index].improvement_owner;
    build(1);
    owner = 0;
    dispatch.OnImprovementConstructed(nullptr, {1, 0, -1, false});
    dispatch.OnImprovementConstructed(f.p, {1, 0, -1, true});
    build(-1);
    build(9);
    check(f.list.empty(), "missing owner, plot, definition or suppressed construction");
    owner = -1;
    f.builder.SetImprovementType(f.p, 1, 0, -1, false);
    build(1);
    check(f.list.size() == 3 && f.list[0].type == 0x72f5bd20 && f.list[0].city_name.empty() &&
          f.list[1].type == 0xd2b63f0d && f.list[1].city_name == "North" &&
          f.list[2].type == 0xd9ebdae2 && f.list[2].city_name == "North", "ordered improvement moments");
    for (const auto& moment : f.list)
        check(moment.actor == 0 && moment.GetExtraData(0x52ab403e) == 1 && moment.location == f.p->location,
              "improvement owner, type and location");
    build(0);
    check(f.list.size() == 4 && f.list.back().GetExtraData(0x52ab403e) == 0, "unique by improvement");
    f.yields.features.changes[f.p->index] = {-1, 0, 0};
    f.plot.resource = 1;
    for (Id i = 2; i <= 8; ++i) build(i);
    check(f.list.size() == 8 && f.list[4].type == 0xe43edfed && f.list[4].city_name.empty() &&
          f.list[5].type == 0xa23b6cb2 && f.list[5].city_name == "North" &&
          f.list[6].type == 0xc0690881 && f.list[7].type == 0x8cfaa979, "world firsts and renewables group");
    for (Id i : {6, 7})
        check(f.list[i].extra == decltype(Moment::extra){{0x3bda8bb9, 1}} && f.list[i].city_name == "North",
              "business stores resource only");
    owner = 1;
    f.plot.resource = -1;
    for (Id i : {1, 2, 6, 5, 4, 3, 7, 8, 1, 2, 7, 8}) build(i);
    check(f.list.size() == 13 && f.list[8].type == 0x8e32c7f4 && f.list[9].type == 0xeb9d972e &&
          f.list[10].type == 0x5a4512e7 && f.list[10].GetExtraData(0x52ab403e) == 6 &&
          f.list[11].type == 0x9463a5fd && f.list[12].type == 0x1a433746 &&
          f.list[11].extra.empty() && f.list[12].extra.empty(), "personal firsts without resource");
    f.yields.features.changes[f.p->index][0] = 1;
    f.plot.city_id = UINT32_MAX;
    build(0);
    check(f.list.size() == 13, "feature bonus needs an owning city");
    f.plot.city_id = 42;
    build(0);
    check(f.list.size() == 14 && f.list.back().type == 0xd2b63f0d && f.list.back().city_name == "North" &&
          f.list.back().actor == 1, "lookup city independently of improvement owner");
    f.history.UnsubscribeFromSignals();
    check(f.signals.improvement_constructed.Empty(), "disconnect improvement");
    f.verify_rng();
}

void subscriptions() {
    Fixture f;
    const ProjectDefinition rows[] = {{"PROJECT_LAUNCH_MARS_BASE"}};
    f.people.projects = rows;
    f.define({0x41fc35d4});
    f.history.SubscribeToSignals();
    check(!f.signals.project_completed.Empty() && !f.signals.resource_monopoly_gained.Empty() &&
          !f.signals.improvement_constructed.Empty() && !f.signals.district_constructed.Empty() &&
          !f.signals.park_constructed.Empty(), "manager registers construction dispatchers");
    culture_operations::NationalParks parks{f.builder};
    parks.DesignatePark(1, f.p->location);
    check(f.list.size() == 1 && f.list.front().actor == 1 && f.scores.GetPlayerCurrentScore(1) == 1,
          "manager subscriptions survive temporary dispatcher destruction");
    f.history.UnsubscribeFromSignals();
    check(f.signals.project_completed.Empty() && f.signals.resource_monopoly_gained.Empty() &&
          f.signals.improvement_constructed.Empty() && f.signals.district_constructed.Empty() &&
          f.signals.park_constructed.Empty(), "manager disconnects construction dispatchers");
    f.verify_rng();
}
} // namespace

int main() {
    try {
        monopoly();
        parks();
        project_definitions();
        projects();
        project_queue_history();
        districts();
        improvements();
        subscriptions();
    } catch (const std::exception& ex) {
        std::cerr << ex.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::History::DistrictConstructedMomentDispatcher
// XP2 test 0x29f1780
void test_0x29f1780() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f1780";
}
// XP2 test 0x29ed710
void test_0x29ed710() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ImprovementConstructedMomentDispatcher
// XP2 test 0x29f23e0
void test_0x29f23e0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f23e0";
}
// XP2 test 0x29ed7f0
void test_0x29ed7f0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed7f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::NationalParkCreatedDispatcher
// XP2 test 0x29f27b0
void test_0x29f27b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f27b0";
}
// XP2 test 0x29ed830
void test_0x29ed830() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed830";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ProjectCompletedMomentDispatcher
// XP2 test 0x29f2a80
void test_0x29f2a80() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29f2a80";
}
// XP2 test 0x29ed850
void test_0x29ed850() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed850";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::History::ResourceMonopolyGained
// XP2 test 0x29eeb70
void test_0x29eeb70() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29eeb70";
}
// XP2 test 0x29ed550
void test_0x29ed550() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29ed550";
}
#endif // XP2 scaffold
