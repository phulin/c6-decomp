#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameplayNotificationFixture.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameComponentFixture.hpp"
#include "PlotRows.hpp"
#include "ConstructionFixture.hpp"
#include "CombatParticipants.hpp"
#include "HealingFixture.hpp"
#include "GameCore/Game/RandomEvents/Damage.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Definition/RealismSetting.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

using namespace Simulation;
using namespace Simulation::RandomEvents;

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

struct Fixture {
    Simulation::Map::LiveCityMap grid{5, 5, false, false};
    GameCore::AI::ValueManager defs{};
    GameCore::Map::Improvement::Yields map{grid, defs};
    ResourceClimate resources{};
    GameCore::Game::Climate::Manager atmosphere{resources, &map};
    GameCore::Map::River::Manager rivers{map};
    GameCore::Map::Feature::Manager features{map};
    GameCore::Map::River::Instance river{};
    Manager events{atmosphere};
    GameCore::Game::Fallout::Manager fallout{grid};
    World::RandomEvents state{};
    GameCore::Random rng{};

    Fixture() {
        events.rivers = &rivers;
        events.features = &features;
        events.fallout = &fallout;
        river.SetType(4);
        river.floodplains = {8, 12, 13};
        rivers.rivers = {&river};
        events.alive_players = {1, 5};
        state.game_end = 11;
        state.volcanoes.normal = {{5, 12, 3}};
        state.volcanoes.wonders = {{6, {12}}};
    }

    void warm() {
        atmosphere.EditValues().co2_per_degree = 4000;
        atmosphere.EditValues().ever_alive_majors = {1};
        resources.definitions[1] = {1, 1000};
        resources.ConsumeResource(1, 1, 3, 0, true);
        check(atmosphere.GetTemperatureChange() == 0.75f, "fixture temperature");
    }
};

void lifecycle() {
    Fixture f;
    using Component = GameCore::Game::RandomEvents;
    Test::ConstructionFixture host;
    GameCore::Unit::Manager units{host.cities};
    healing_tests::Log health;
    Test::DistrictEffects defenses;
    GameCore::Game::Climate::Manager climate{f.resources, &host.yields};
    Components::Context context;
    GameCore::XP2::Game::Instance game{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    game.resolve_game = Simulation::Test::GameFactory;
    game.RegisterComponents();
    check(!Component::Get(game) && !Component::Edit(game) && game.events_index == 28 &&
          game.events_hash == GameCore::Utilities::MakeHash("RandomEvents"), "event component identity");
    Component::RegisterComponent(game, "RandomEvents", [&] { return Component::CreateComponent(climate, host.builder, units, health, defenses).release(); });
    game.resolve_map = Simulation::Test::MapFactory;
    game.CreateComponents();
    auto* c = Component::Edit(game);
    check(c && Component::Get(game) == c && c->archive_id == 0x50ffff && game.m_kComponentRegistry.size() == 34,
          "registered event component and archive ID");
    auto& world = c->world;
    auto& events = c->events;
    world.realism = 7;
    world.configured_realism = 4;
    world.choices.events = {{3}};
    world.choices.weights = {{0, 10}};
    events.triggerable = {{33}};
    events.history.emplace_back();
    Chances* categories[]{&events.storms, &events.floods, &events.fires,
                          &events.droughts, &events.eruptions, &events.one_offs};
    for (auto* category : categories) *category = {5, -2};
    c->Initialize(&game);
    check(c->parent == &game && events.damage_manager == c && world.manager == &events && world.GetRealism() == 4 && events.history.empty() &&
          world.choices.events[0].type == 3 && world.choices.GetTotalWeight() == 10 &&
          events.triggerable[0].type == 33, "initialization retains candidate lists until compilation");
    for (auto* category : categories)
        check(!category->percent_q8 && !category->climate_increase_q8, "category chance pair reset");
    GameCore::Definition::RealismSetting row;
    row.m_RealismSettingTypeHash = 12345;
    const GameCore::Definition::RealismSetting* find[]{&row};
    c->SetRealism(7, find, 2, f.rng);
    check(world.realism == -1 && events.triggerable.size() == 1, "unknown realism ignored");
    c->SetRealism(12345, find, 2, f.rng);
    check(world.GetRealism() == 0 && events.triggerable.empty() && world.choices.events.empty() &&
          world.choices.weights.empty(), "valid zero realism index triggers compilation");
    events.history.emplace_back();
    {
        Test::GameplayNotifications notices(host.game, {0xab83acad, 0x5257bcaf, 0x86a4c53d, 0x2dbbe750});
        auto& repository = notices.live.context.m_pkDefinitions;
        repository = std::make_unique<GameCore::Definition::Repository>();
        auto& rows = const_cast<GameCore::Definition::RandomEventCollection&>(repository->GetRandomEventDefinitions());
        for (int i = 0; i < 4; ++i) {
            auto row = std::make_unique<GameCore::Definition::RandomEvent>();
            row->SetCollectionIndex(i);
            row->SetSeverity(i);
            rows.push_back(std::move(row));
        }
        host.game.components = &game;
        host.game.lists.majors = host.game.lists.ever_alive = host.game.allocation = {0, 1};
        GameCore::Map::Player::Visibility::Manager sight{host.game};
        host.game.visibility = &sight;
        sight.Initialize(5, 5, false, false);
        sight.EditVisibility(0).SetGroupRevealed(Visibility::combined, 12, true);
        world.volcanoes.normal = {{5, 12, 3}};
        using Event = GameCore::RandomEventTypes;
        using Volcano = GameCore::NamedVolcanoTypes;
        using River = GameCore::NamedRiverTypes;
        const auto& records = notices.manager.players[0].records;
        const auto location = f.grid.GetPlotXY(12);
        f.features.SendNotification(Volcano(6), Event(0), 2, 3, 4, 5);
        f.rivers.SendNotification(River(4), Event(1), true, 2, 3, 4, 5);
        f.fallout.SendNotification(nullptr, location, Event(2), 2, 3, 4);
        f.fallout.SendNotification(&host.city, location, Event(3), 2, 3, 4);
        check(records.empty(), "missing volcano, absent mitigation, missing city and invalid severity");
        f.features.SendNotification(Volcano(5), Event(0), 2, 3, 4, 5);
        f.rivers.SendNotification(River(4), Event(1), false, 2, 3, 4, 5);
        f.fallout.SendNotification(&host.city, location, Event(2), 2, 3, 4);
        f.fallout.SendNotification(&host.city, location, Event(2), 5, 3, 4);
        check(records.size() == 3 && notices.manager.players[1].records.empty() &&
              records.front().type == 0xab83acad && records.front().location == location &&
              std::next(records.begin())->type == 0x5257bcaf && std::next(records.begin())->location == f.grid.GetPlotXY(8) &&
              records.back().type == 0x86a4c53d && records.back().location == location,
              "any revealed floodplain qualifies, duplicate accident suppressed");
        check(std::get<int>(std::next(records.begin())->summary_arguments.at(4).value) == 5 &&
              std::get<int>(records.back().summary_arguments.at(1).value) == 2 &&
              !notices.blocks && !notices.activations, "fertility and first damage kept without blocking");
        auto district = std::make_unique<GameCore::Definition::District>();
        district->SetDistrictType("DISTRICT_TEST_DAM");
        district->SetName("LOC_TEST_DAM");
        const_cast<GameCore::Definition::DistrictCollection&>(repository->GetDistrictDefinitions()).push_back(std::move(district));
        f.rivers.districts = {{0, true}};
        PlotYield::DistrictState dam{0, true, false, false, 1};
        f.map.plots.at(12).district = &dam;
        f.events.definitions = {{1, floodplain, 1}};
        GameCore::Game::HistoricalEvent flood;
        f.events.TriggerRiverEvent({1, 1, 4}, flood, f.rng);
        check(records.size() == 4 && records.back().type == 0x2dbbe750 &&
              std::get<SavedText>(records.back().summary_arguments.at(1).value).key == "LOC_TEST_DAM" &&
              !f.rng.calls, "mitigated flood resolves dam and suppresses damage rolls");
        host.game.components = nullptr;
    }
    c->Uninitialize();
    check(world.realism == 0 && events.history.size() == 1, "empty shutdown");
    c->Reset();
    check(world.realism == -1 && events.history.empty(), "reset reuses the world binding");
}

void eligibility() {
    Fixture f;
    auto& m = f.events;
    m.definitions = {{.type=2, .effect_operator=fire,
                      .frequencies={{std::nullopt, 8}, {1, 0}, {3, 1.25f}, {3, 4}}}};
    m.event_index = [](Id value) { return value == -100 ? 2 : value; };
    check(m.GetFrequency(3, -100) == 1.25f && m.GetFrequency(1, 2) == 0 &&
          m.GetFrequency(-1, 2) == 0 && m.GetFrequency(3, 9) == 0, "first resolved frequency");
    for (auto kind : {fire, meteor_shower, comet_strike, solar_flare}) {
        Definition row{1, kind};
        m.local_player = -1;
        m.allowance = 0;
        m.multiplayer = false;
        check(m.IsEventAllowed(row), "observer bypasses capability");
        m.local_player = 4;
        check(!m.IsEventAllowed(row), "denied allowance");
        m.allowance = 2;
        check(!m.IsEventAllowed(row), "single player requires allowance one");
        m.multiplayer = true;
        check(m.IsEventAllowed(row), "multiplayer allowance two");
        m.allowance = 1;
        check(m.IsEventAllowed(row), "multiplayer allowance one");
        m.allowance = 3;
        check(!m.IsEventAllowed(row), "out-of-range allowance");
    }
    for (auto kind : {storm, drought, one_off, Climate::sea_level, floodplain, volcano})
        check(m.IsEventAllowed({2, kind}), "ungated operator");
}

void weights() {
    Fixture f;
    f.warm();
    auto& m = f.events;
    m.definitions = {
        {.type=1, .effect_operator=storm, .severity=3, .chance_increase_per_degree=25},
        {.type=2, .effect_operator=floodplain, .severity=1, .chance_increase_per_degree=25},
        {.type=3, .effect_operator=volcano, .severity=2, .chance_increase_per_degree=25},
        {.type=4, .effect_operator=feature, .severity=2, .chance_increase_per_degree=-25}
    };
    check(m.GetScaledWeightForMap(21) == 21, "no standard map definition");
    m.standard_map_area = 50;
    check(m.GetScaledWeightForMap(21) == 10 && m.GetScaledWeightForMap(-21) == -10,
          "map ratio truncates toward zero");
    EventChoices out;
    Id increase = 4;
    check(!m.PopulateClimateEvents(1, 0, out, increase) &&
          !m.PopulateClimateEvents(8, 4, out, increase) && out.events.empty() && increase == 4,
          "missing and nonpositive climate cases");
    check(m.PopulateClimateEvents(1, 2.19f, out, increase) == 11 && increase == 5 &&
          out.events.back() == PossibleEvent{1, 3}, "scale after truncating tenths, then heat");
    GameCore::Map::River::Instance prior{}, empty{}, unnamed{};
    prior.SetType(9);
    prior.floodplains = {1};
    prior.floods = {{1, 1, 1, true}};
    f.river.floods = {{4, 1, 2, false}};
    empty.SetType(7);
    unnamed.SetType(-1);
    unnamed.floodplains = {4};
    f.rivers.rivers = {&empty, &prior, &unnamed, &f.river};
    check(m.PopulateRiverEvents(2, 1.09f, out, increase) == 26 && increase == 8 &&
          out.events[1] == PossibleEvent{2, 1, 9} && out.weights[1].weight == 11 &&
          out.events[2] == PossibleEvent{2, 1, 4} && out.weights[2].weight == 15,
          "floodable named rivers, first occurrence per severity, no map scaling");
    auto& v = f.state.volcanoes;
    v.normal = {{-1, 1, 1}, {9, 2, 0}, {8, 3, 2}, {3, 4, 1}};
    v.normal.back().eruptions = {{2, 3, 2}};
    check(!m.PopulateVolcanoEvents(v, 1, 4, out, increase) &&
          !m.PopulateVolcanoEvents(v, 3, -1, out, increase) &&
          m.PopulateVolcanoEvents(v, 3, 1, out, increase) == 26 &&
          out.events[3] == PossibleEvent{3, 2, -1, 8} && out.weights[3].weight == 15 &&
          out.events[4] == PossibleEvent{3, 2, -1, 3} && out.weights[4].weight == 11 &&
          increase == 11, "active named volcanoes only");
    v.wonders.push_back({8, {16}});
    check(m.PopulatePossibleEventsNaturalWonders(v, 4, 1, out, 6, increase) == 11 &&
          increase == 9 && out.events.back() == PossibleEvent{4, 2, -1, -1, 6},
          "matching natural wonder and negative temperature adjustment");
    for (std::size_t i = 0; i < out.events.size(); ++i)
        check(out.weights[i].index == static_cast<Id>(i), "parallel weighted indices");
}

void compilation() {
    Fixture f;
    f.warm();
    auto& m = f.events;
    auto& choices = f.state.choices;
    m.definitions = {
        {.type=1, .effect_operator=storm, .chance_increase_per_degree=40, .frequencies={{1, 1}}},
        {.type=2, .effect_operator=drought, .unit_triggered=true, .frequencies={{1, 9}}},
        {.type=3, .effect_operator=fire, .chance_increase_per_degree=-40, .frequencies={{1, 1}}},
        {.type=4, .effect_operator=volcano, .frequencies={{1, 1}}},
        {.type=5, .effect_operator=feature, .natural_wonder=6, .frequencies={{1, 1}}},
        {.type=6, .effect_operator=feature, .frequencies={{1, 1}}},
        {.type=7, .effect_operator=floodplain, .frequencies={{1, 1}}},
        {.type=8, .effect_operator=meteor_shower, .frequencies={{1, 1}}},
        {.type=9, .effect_operator=nuclear_accident, .frequencies={{1, 1}}},
        {.type=10, .effect_operator=storm, .frequencies={{1, -1}}},
        {.type=11, .effect_operator=0, .frequencies={{1, 9}}}
    };
    f.fallout.buildings = {{true, 0}};
    f.fallout.AddNuclearReactor(3, 0);
    f.fallout.reactors.back().age = 4;
    m.CompilePossibleEvents(f.state, 1, 7, f.rng);
    check(choices.events == std::vector<PossibleEvent>{{1, 0}, {3, 0}, {4, 0, -1, 5},
              {5, 0, -1, -1, 6}, {7, 0, 4}, {8, 0}, {9, 0, -1, -1, -1, 3}, {}} &&
          choices.GetTotalWeight() == 100 && choices.weights.back().weight == 27 &&
          m.triggerable == std::vector<PossibleEvent>{{2, 0}} && f.rng.calls == 0,
          "definition order, unit separation and no-event remainder");
    check(m.storms.percent_q8 == 13 * 256 && m.storms.climate_increase_q8 == 3 * 256 &&
          m.fires.percent_q8 == 7 * 256 && !m.fires.climate_increase_q8 &&
          m.eruptions.percent_q8 == 26 * 256 && m.one_offs.percent_q8 == 10 * 256 &&
          m.floods.percent_q8 == 13 * 256 && !m.droughts.percent_q8, "six Q8 chance pairs");
    f.state.game_end = 2;
    m.CompilePossibleEvents(f.state, 1, 7, f.rng);
    check(choices.events.size() == 7 && choices.GetTotalWeight() == 73 &&
          m.eruptions.percent_q8 == 35 * 256 && m.storms.climate_increase_q8 == 4 * 256,
          "weights above ten times game length use their sum");
    m.definitions = {{.type=2, .effect_operator=drought, .unit_triggered=true, .frequencies={{1, 9}}}};
    m.CompilePossibleEvents(f.state, 1, 7, f.rng);
    check(choices.events.empty() && choices.weights.empty() && m.triggerable.size() == 1 &&
          !m.storms.percent_q8 && !m.storms.climate_increase_q8, "no blank event for empty list");
    m.CompilePossibleEvents(f.state, 0, 7, f.rng);
    check(m.triggerable.empty() && !f.rng.calls, "unit list reset");
}

void boundaries() {
    Fixture f;
    auto& m = f.events;
    m.definitions = {
        {.type=1, .effect_operator=drought, .frequencies={{1, 0.01f}}},
        {.type=2, .effect_operator=solar_flare, .frequencies={{1, 1}}},
        {.type=3, .effect_operator=fire, .frequencies={{1, 1}}}
    };
    m.local_player = 1;
    m.CompilePossibleEvents(f.state, 1, 1, f.rng);
    auto& choices = f.state.choices;
    check(choices.events == std::vector<PossibleEvent>{{1, 0}, {}} &&
          choices.weights[0].weight == 0 && choices.weights[1].weight == 100 &&
          choices.ChooseEvent(f.rng).type == -1 && f.rng.calls == 1,
          "zero-weight entry retained, gated events absent");
    m.definitions[0].frequencies[0].occurrences = 10;
    m.CompilePossibleEvents(f.state, 1, 1, f.rng);
    check(choices.events.size() == 1 && m.droughts.percent_q8 == 100 * 256, "exact budget");
    m.definitions[0].frequencies[0].occurrences = 838860.8f;
    m.CompilePossibleEvents(f.state, 1, 1, f.rng);
    check(choices.weights[0].weight == 8388608 && choices.weights[1].weight == 8388708 &&
          m.droughts.percent_q8 == -2147483647 - 1, "Q8 category wrap, full width list weights");
    try {
        m.ApplyEvent(f.state, {1}, 1, f.rng);
        check(false, "unsupplied climate trigger silently applied");
    } catch (const std::logic_error&) {
        check(m.history.empty() && f.rng.calls == 1, "external trigger boundary");
    }
}

void sea_level() {
    Fixture f;
    auto& m = f.events;
    m.definitions = {
        {.type=1, .effect_operator=storm, .frequencies={{1, 1}}},
        {.type=2, .effect_operator=storm, .unit_triggered=true, .frequencies={{1, 1}}},
        {.type=3, .effect_operator=Climate::sea_level, .climate_points=7, .frequencies={{1, 1}}},
        {.type=4, .effect_operator=Climate::sea_level, .climate_points=3, .frequencies={{1, 0}}},
        {.type=5, .effect_operator=Climate::sea_level, .severity=2, .climate_points=6,
         .frequencies={{1, 1}}},
        {.type=6, .effect_operator=Climate::sea_level, .climate_points=4, .frequencies={{1, 1}}}
    };
    auto& climate = f.atmosphere;
    climate.EditValues().realism = 1;
    climate.EditValues().realism_points[1] = 6;
    climate.EditValues().last_sea_level_points = 2;
    climate.events = {{5, 99, 6, 0, 2, 11, true}};
    auto& choices = f.state.choices;
    m.CompilePossibleEvents(f.state, 1, 9, f.rng);
    check(choices.events == std::vector<PossibleEvent>{{5, 2}} && choices.GetTotalWeight() == 1 &&
          m.storms.percent_q8 == 10 * 256 && m.triggerable.size() == 1 && !f.rng.calls,
          "first qualifying threshold takes priority while retaining counters");
    bool signal = false;
    climate.effects.sea_level_signal = [&](Id type) {
        check(type == 5 && climate.EditValues().halt_flood_fertility && m.history.empty(), "signal before history");
        signal = true;
    };
    m.ApplyEvent(f.state, choices.ChooseEvent(f.rng), 9, f.rng);
    check(signal && f.rng.calls == 1 && f.rng.seed == 0x3039 && climate.EditValues().last_sea_level_points == 6 &&
          m.history.size() == 1 && m.history[0].type == 5 && m.history[0].end_turn == 9,
          "forced selection still draws once, sea trigger writes climate and history");
    m.CompilePossibleEvents(f.state, 1, 10, f.rng);
    check(choices.events == std::vector<PossibleEvent>{{1, 0}, {}} &&
          choices.ChooseEvent(f.rng).type == -1 && f.rng.calls == 2, "threshold cannot repeat");
}

void accidents() {
    Fixture f;
    auto& events = f.events;
    GameCore::Game::Fallout::Manager fallout{f.grid};
    events.fallout = &fallout;
    events.definitions = {{.type=9, .effect_operator=nuclear_accident, .severity=3,
        .frequencies={{1, 1.5f}}, .damage={{7, 100}, {8, 0}}, .min_turn_at_risk=4, .hexes=1}};
    fallout.AddNuclearReactor(1, 0);
    fallout.AddNuclearReactor(12, 1);
    fallout.AddNuclearReactor(18, 5);
    fallout.reactors[0].age = 3;
    fallout.reactors[1].age = 5;
    fallout.reactors[2].age = 4;
    GameCore::City::Buildings city{{{12, 0, false}}}, other{{{18, 0, true}}};
    events.buildings_at = [&](int i) -> GameCore::City::Buildings* {
        return i == 12 ? &city : i == 18 ? &other : nullptr;
    };
    fallout.is_city = [](int) { return false; };
    fallout.district_type = [](int) { return 0; };
    EventChoices out;
    check(!events.PopulatePossibleNuclearAccidents(1, 9, out) && out.events.empty(),
          "no matching building definition");
    fallout.buildings = {{true, {}}, {false, 1}, {true, 0}};
    out.events.push_back({});
    check(events.PopulatePossibleNuclearAccidents(1, 9, out) == 3 && out.events.size() == 2 &&
          out.weights[0].index == 1 && out.events[1] == PossibleEvent{9, 3, -1, -1, -1, 12},
          "age times frequency minus threshold, pillage and append index");
    other.entries[0].pillaged = false;
    out = {};
    check(events.PopulatePossibleNuclearAccidents(2, 9, out) == 1 && out.events.size() == 2 &&
          out.weights[1].weight == 0, "fallback frequency and inclusive threshold");
    other.entries[0].pillaged = true;
    events.CompilePossibleEvents(f.state, 1, 20, f.rng);
    check(f.state.choices.GetTotalWeight() == 100 && f.state.choices.weights.back().weight == 97 &&
          !f.rng.calls, "live accident weight in the no-event remainder");

    f.map.plots[13].impassable = true;
    GameCore::Game::PlayerRandomDamageArray probe;
    events.RollAccidentDamage({7, 100}, *f.grid.GetPlot(13), probe, f.rng);
    check(!f.rng.calls && probe.empty(), "impassable ring tile skips draw");
    {
        GameCore::Game::PlayerRandomDamageArray temporary;
        temporary.districts = {5, 9};
        temporary[1].tiles = 3;
        probe = temporary;
    }
    check(probe.districts == std::vector<Id>{5, 9} && probe.at(1).tiles == 3,
          "district and damage records outlive the source");
    GameCore::Game::HistoricalEvent record;
    events.TriggerNuclearAccident({9, 3}, record, 20, f.rng);
    check(!f.rng.calls && fallout.reactors[1].last_accident == -1, "invalid accident site");
    std::vector<int> hits;
    std::string log;
    events.effects.deal_damage = [&](int rule, int plot, GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& stream) {
        check(rule == 7 && &stream == &f.rng && city.IsPillaged(0) &&
              fallout.reactors[1].last_accident == 20, "stamp and pillage precede damage");
        ++damage[1].tiles;
        ++damage[5].units;
        ++damage[2].population;
        hits.push_back(plot);
    };
    events.effects.site_name = [](const PossibleEvent&) { return "Coast"; };
    events.effects.damage_signal = [&](int type, const GameCore::Game::PlayerRandomDamageArray& damage) {
        check(type == 9 && record.damage.tiles == 6 && damage.at(2).population == 6,
              "history precedes damage signal and excludes nonliving totals");
        log += 'S';
    };
    events.effects.report_event = [&](int type, int site, int severity, bool prevented) {
        check(type == 9 && site == 12 && severity == 3 && !prevented, "accident report");
        log += 'R';
    };
    events.effects.notify = [&](const PossibleEvent&, bool, Damage damage, int) {
        check(damage.tiles == 6 && damage.units == 6 && !damage.population, "living damage totals");
        log += 'N';
    };
    events.TriggerNuclearAccident(out.events.front(), record, 20, f.rng);
    check(record.name == "Coast" && record.current_plot == 12 && record.start_plot == 12 &&
          log == "SRN" && hits.size() == 6 && hits.front() == 12 && f.rng.calls == 12,
          "each rule visits the center and five passable neighbors");
    out = {};
    check(!events.PopulatePossibleNuclearAccidents(1, 9, out) && out.events.empty(),
          "pillaged building prevents a repeat");
}

void application() {
    GameCore::Game::HistoricalEvent original;
    original.type = 1;
    original.river = 2;
    original.volcano = 3;
    original.feature = 4;
    original.start_plot = 5;
    original.current_plot = 6;
    original.direction = 7;
    original.start_turn = 8;
    original.end_turn = 9;
    original.damage = {10, 11, 12};
    original.fertility_added = 13;
    original.name = std::string(64, 'A');
    original.spread = true;
    auto matches = [](const GameCore::Game::HistoricalEvent& event) {
        return event.type == 1 && event.river == 2 && event.volcano == 3 && event.feature == 4 &&
            event.start_plot == 5 && event.current_plot == 6 && event.direction == 7 &&
            event.start_turn == 8 && event.end_turn == 9 && event.damage.tiles == 10 &&
            event.damage.population == 11 && event.damage.units == 12 &&
            event.fertility_added == 13 && event.name == std::string(64, 'A') && event.spread;
    };
    GameCore::Game::HistoricalEvent copied(original);
    original.name.front() = 'B';
    check(matches(copied), "history copy owns an independent name");
    GameCore::Game::HistoricalEvent moved(std::move(copied));
    check(matches(moved) && copied.spread && copied.current_plot == 6, "history move retains source scalars");
    check(&(copied = moved) == &copied && matches(copied) && copied.name.data() != moved.name.data(),
          "copy assignment retains damage and owns a distinct name");
    check(&(original = std::move(copied)) == &original && matches(original) && copied.spread &&
          copied.fertility_added == 13, "move assignment transfers the name and copies history scalars");
    GameCore::Game::HistoricalEvent blank;
    check(blank.type == -1 && blank.river == -1 && blank.volcano == -1 && blank.feature == -1 &&
          blank.start_plot == -1 && blank.current_plot == -1 && blank.direction == -1 &&
          blank.start_turn == -1 && blank.end_turn == -1 && !blank.damage.tiles &&
          !blank.damage.population && !blank.damage.units && !blank.fertility_added &&
          blank.name.empty() && !blank.spread, "initialized history fields");
    Fixture f;
    auto& m = f.events;
    m.definitions = {
        {.type=1, .effect_operator=storm, .severity=3, .duration=5},
        {.type=2, .effect_operator=drought, .severity=2, .duration=5},
        {.type=3, .effect_operator=fire, .unit_triggered=true},
        {4, nuclear_accident}, {5, feature}, {6, 0}
    };
    m.local_player = 0;
    m.economic = Economic{150};
    auto apply = [&](PossibleEvent event) { m.ApplyEvent(f.state, event, 13, f.rng); };
    apply({99});
    apply({3});
    check(m.history.empty() && !f.rng.calls, "missing or forbidden event rejected");
    m.event_index = [](Id type) { return type == -101 ? 1 : type; };
    m.river_index = [](Id type) { return type == -102 ? 4 : type; };
    m.volcano_index = [](Id type) { return type == -103 ? 5 : type; };
    m.feature_index = [](Id type) { return type == -104 ? 6 : type; };
    m.trigger_climate = [&](PossibleEvent& event, GameCore::Game::HistoricalEvent& record, GameCore::Random& rng) {
        check(&rng == &f.rng && record.start_turn == 13 && record.end_turn == 13 &&
              record.start_plot == -1 && record.current_plot == -1, "history defaults before trigger");
        if (event.type == 1) {
            check(event == PossibleEvent{1, 3, 4, 5, 6, 12} && record.spread &&
                  record.river == 4 && record.volcano == 5 && record.feature == 6 && m.history.empty(),
                  "spread flag, fallback severity and resolved types");
        }
        if (event.type == 2) check(event.severity == 2, "default severity");
        if (event.type == 3) check(event.severity == 9, "explicit severity");
        record.start_plot = event.plot;
        record.current_plot = 2;
        event.type = -1;
        rng.Get(3);
    };
    const PossibleEvent selected{-101, -2, -102, -103, -104, 12};
    m.ApplyEvent(f.state, selected, 13, f.rng);
    check(selected.type == -101 && m.history[0].type == 1 && m.history[0].end_turn == 18,
          "selected event is copied and storm duration is unscaled");
    m.allowance = 1;
    apply({3, 9, -1, -1, -1, 12});
    apply({2, -1, -1, -1, -1, 1});
    check(m.history.back().end_turn == 20 && f.rng.calls == 3, "only drought scales duration");
    m.trigger_accident = [&](PossibleEvent& event, GameCore::Game::HistoricalEvent& record, GameCore::Random& rng) {
        check(event.type == 4 && &rng == &f.rng, "accident delegation");
        record.damage.tiles = 6;
    };
    apply({4});
    apply({5});
    apply({6});
    check(m.history.size() == 6 && m.history[3].damage.tiles == 6 &&
          m.history[4].feature == -1 && m.history.back().end_turn == 13 && f.rng.calls == 3,
          "accident, unresolved natural wonder and unknown operator still append history");
    auto records = m.GetEventsForTurn(13);
    check(records.size() == 6 && records[0] == &m.history[0] && records[5] == &m.history[5] &&
          m.GetEventsForTurn(14).empty(), "history lookup uses start turn only");
    check(m.GetCurrentTurnEventAtPlot(13, 12) == records[0] &&
          !m.GetCurrentTurnEventAtPlot(13, 2), "start plot lookup includes spread");
    check(m.GetCurrentTurnEvent(13) == records[2] && !m.GetCurrentTurnEvent(14),
          "automatic lookup skips spread and unit triggers");
    records[2]->type = 100;
    check(m.GetCurrentTurnEvent(13) == records[3], "returned pointers alias history, missing definitions skip");
}

void affected_cities() {
    Fixture f;
    auto& events = f.events;
    auto& sites = f.state.volcanoes;
    using Cities = std::vector<WorkerCityID>;
    auto affected = [&] { return events.GetCurrentAffectedCities(17, sites); };
    check(affected().empty(), "no event gives no cities");
    events.definitions = {{0, floodplain}, {1, storm}, {2, feature}, {3, drought}};
    auto& event = events.history.emplace_back();
    event.start_turn = 17;
    check(affected().empty(), "unresolved history type skipped");
    event.type = 0;
    event.start_plot = 8;
    event.current_plot = 0;
    check(!f.rivers.GetRiverInstanceForFloodplain(0) &&
          f.rivers.GetRiverInstanceForFloodplain(12) == &f.river && affected().empty(),
          "flood query uses current plot instead of start plot or river type");
    f.river.floodplains = {13, 12, 8, 12, 2, 14};
    auto own = [&](int plot, int owner, std::uint32_t id) {
        f.map.plots.at(plot).owner = owner;
        f.map.plots.at(plot).city_id = id;
    };
    own(13, 5, 9);
    own(12, 1, 9);
    own(8, 5, 9);
    own(2, -1, 33);
    own(14, 5, UINT32_MAX);
    event.current_plot = 12;
    check(affected() == Cities{{5, 9}, {1, 9}, {5, UINT32_MAX}},
          "first occurrence order, full city IDs and owner-only validity");
    own(8, 5, 10);
    check(affected() == Cities{{5, 9}, {1, 9}, {5, 10}, {5, UINT32_MAX}},
          "affected city list reads current ownership");
    event.type = 1;
    Simulation::Weather::Context weather{events};
    f.atmosphere.Initialize(&weather);
    const auto& model = f.atmosphere.GetStormModel();
    std::vector<Id> plots{33};
    check(model.GetFirstActiveStorm() == GameCore::StormID{} && !model.GetStormPlots(-1, plots) &&
          plots.empty() && affected().empty(), "empty storm list clears the output");
    weather.storms = {{1, 10, 12, 12, 0, 1}, {1, 10, 12, 8, 0, 1}};
    weather.active_storms = {1, 0};
    check(model.GetFirstActiveStorm() == GameCore::StormID{1} && model.GetStormPlots(1, plots) == 1 &&
          plots == std::vector<Id>{8} && affected() == Cities{{5, 10}},
          "first active storm supplies the footprint independently of the history location");
    event.type = 2;
    event.feature = 6;
    const Id adjacent = f.grid.GetAdjacentPlot(f.grid.GetPlotXY(12), 0)->index;
    own(adjacent, 3, 27);
    f.map.plots[adjacent].feature = 4;
    check(affected().empty(), "unresolved wonder reference has no footprint");
    events.definitions[2].natural_wonder = 99;
    check(affected() == Cities{{3, 27}}, "wonder lookup uses history feature and collapses repeats");
    event.type = 3;
    check(affected().empty() && f.rng.calls == 0 && events.history.size() == 1,
          "drought has no affected-city branch and queries consume no RNG");
}

void flooding() {
    Fixture f;
    auto& m = f.events;
    m.definitions = {{.type=9, .effect_operator=floodplain, .severity=2,
                      .damage={{20, 82}, {21, 100}}}};
    std::vector<Id> trace;
    m.effects.avoids = [](Id plot, Id) { return plot == 12; };
    m.effects.notify_avoided = [&](Id plot, Id) { trace.push_back(plot); };
    m.effects.report_event = [&](Id type, Id plot, Id severity, bool prevented) {
        check(type == 9 && plot == 8 && severity == 2 && f.river.GetFloods(2) > 0, "flood marked first");
        trace.push_back(prevented ? 1 : 0);
    };
    m.effects.deal_damage = [&](Id rule, Id plot, GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random& rng) {
        check(&rng == &f.rng, "flood damage stream");
        trace.push_back(rule * 100 + plot);
        ++damage[1].tiles;
        ++damage[5].units;
        ++damage[7].population;
    };
    m.effects.damage_signal = [&](Id type, const GameCore::Game::PlayerRandomDamageArray& damage) {
        check(type == 9 && damage.at(7).population == 3, "signal precedes alive player filter");
        trace.push_back(30);
    };
    Damage damage{1, 2, 3};
    Id protector = -1;
    check(!m.FloodRiver(4, 99, 1, protector, damage, f.rng) && !f.rng.calls && trace.empty(),
          "unknown flood event");
    check(!m.FloodRiver(4, 9, 2, protector, damage, f.rng) &&
          trace == std::vector<Id>{0, 2008, 12, 2108, 2113, 30} &&
          damage.tiles == 4 && damage.population == 2 && damage.units == 6 &&
          f.rng.calls == 4 && f.rng.seed == 0xd6651c2c,
          "damage row first, skipped draws, strict equality rejection, one avoidance notice");
    trace.clear();
    m.prevention_districts[4] = 5;
    m.prevention_wonders[4] = 1;
    f.defs.yields = {{1}};
    m.definitions[0].yields = {{0, 2, 100}};
    f.map.plots[8].feature = 2;
    m.effects.visible = [](Id) { return true; };
    m.effects.report_yield = [&](Id plot, Id, Id) {
        check(plot == 8 && f.rng.calls == 5, "first fertility draw immediately after mitigation");
        trace.push_back(40);
    };
    m.effects.notify = [&](const PossibleEvent&, bool prevented, Damage loss, Id fertility) {
        check(prevented && !loss.tiles && fertility == 1, "protected flood notification");
        trace.push_back(41);
    };
    GameCore::Game::HistoricalEvent record;
    record.start_turn = 3;
    m.effects.site_name = [](const PossibleEvent&) { return "River"; };
    m.effects.prevention_signal = [&](Id player, Id river, Id type) {
        check(player == 5 && river == 4 && type == 9 && record.name == "River" &&
              record.fertility_added == 1, "district before wonder, signal after record");
        trace.push_back(42);
    };
    m.TriggerRiverEvent({9, 0, 4}, record, f.rng);
    check(trace == std::vector<Id>{1, 40, 41, 42} && record.start_plot == 8 &&
          record.current_plot == 8 && f.river.GetFloods(2) == 2 && f.rng.calls == 7,
          "protected flood uses definition severity and bypasses damage");
    m.prevention_districts.clear();
    m.effects.notify = {};
    m.effects.prevention_signal = {};
    f.atmosphere.EditValues().halt_flood_fertility = true;
    trace.clear();
    m.ApplyEvent(f.state, {9, -1, 4}, 4, f.rng);
    check(trace == std::vector<Id>{1} && m.history.back().fertility_added == 0 &&
          f.river.GetFloods(2) == 3 && f.rng.calls == 7, "wonder protection with fertility halted");
    EventChoices out;
    Id increase = 0;
    check(m.PopulateRiverEvents(9, 1, out, increase) == 10, "next flood no longer boosted");
}

void eruptions() {
    Fixture f;
    auto& m = f.events;
    auto& sites = f.state.volcanoes;
    m.definitions = {{.type=1, .effect_operator=volcano, .severity=2,
                      .damage={{1, 100, 100}, {2, 100, 100}}},
                     {.type=2, .effect_operator=feature, .severity=1, .natural_wonder=6,
                      .damage={{3, 0, 100}}}};
    f.defs.resources = PlotRows::resources({{10, 0xa3fcd07b, "bonus"}, {11, 2, "other"}});
    f.map.plots[0].resource = 0;
    f.map.plots[1].resource = 1;
    m.RemoveBonusResource(0);
    m.RemoveBonusResource(0);
    m.RemoveBonusResource(1);
    check(f.map.plots[0].resource == -1 && f.map.plots[1].resource == 1, "only bonus removed");
    f.defs.features = PlotRows::features({{10}, {11}, {12}});
    f.map.plots[17].feature = 0;
    f.map.plots[13].feature = 1;
    f.map.plots[7].feature = 2;
    f.map.plots[6].impassable = true;
    f.map.plots[17].resource = f.map.plots[13].resource = f.map.plots[10].resource = 0;
    m.eruptable_features.insert(1);
    f.atmosphere.removable_features.insert(2);
    m.extra_range = true;
    std::vector<Id> hits;
    std::vector<Id> trace;
    f.atmosphere.effects.resource_changed = [&](Id plot, Id type, Id amount) {
        check(plot == 13 && type == -1 && amount == 0 && !f.rng.calls, "remove bonus before draw");
        trace.push_back(1);
    };
    m.effects.deal_damage = [&](Id rule, Id plot, GameCore::Game::PlayerRandomDamageArray& damage, GameCore::Random&) {
        hits.push_back(rule * 100 + plot);
        ++damage[1].tiles;
    };
    m.effects.report_event = [&](Id, Id plot, Id, bool) {
        check(plot == 12, "report at volcano");
        trace.push_back(2);
    };
    m.effects.damage_signal = [&](Id, const GameCore::Game::PlayerRandomDamageArray&) { trace.push_back(3); };
    Damage damage;
    m.EruptVolcano(sites, 5, 1, 8, damage, f.rng);
    std::vector<Id> expected{113, 107, 111, 116, 213, 207, 211, 216};
    for (Id plot : {10, 15, 21, 5, 22, 1, 23, 2, 18, 3, 8, 14}) {
        expected.push_back(100 + plot);
        expected.push_back(200 + plot);
    }
    check(hits == expected && trace == std::vector<Id>{1, 2, 3} && damage.tiles == 32 &&
          f.rng.calls == 32 && f.rng.seed == 0x642b7e60 &&
          f.map.plots[17].resource == 0 && f.map.plots[10].resource == 0 &&
          sites.normal[0].GetEruptions(2) == 1, "inner feature gates and outer ring ordering");
    m.EruptVolcanoNaturalWonders(sites, 6, 2, 9, damage, f.rng);
    check(f.rng.calls == 36 && f.rng.seed == 0x473a208c && damage.tiles == 32 &&
          sites.wonders[0].GetEruptions(1) == 1, "wonder ignores extra range, zero chance still draws");

    m.definitions[0].damage.clear();
    m.definitions[1].damage.clear();
    f.defs.yields = {{1}};
    m.definitions[0].yields = m.definitions[1].yields = {{0, 1, 100}};
    m.effects.visible = [](Id plot) { return plot == 13; };
    m.effects.report_yield = [&](Id, Id, Id) { trace.push_back(4); };
    m.effects.notify = [&](const PossibleEvent&, bool, Damage, Id) { trace.push_back(5); };
    m.effects.site_name = [&](const PossibleEvent& event) {
        trace.push_back(6);
        return event.feature == -1 ? "Peak" : "Wonder";
    };
    GameCore::Game::HistoricalEvent record;
    record.start_turn = 10;
    trace.clear();
    m.TriggerVolcanoEvent(sites, {1, 0, -1, 5}, record, f.rng);
    check(trace == std::vector<Id>{2, 3, 4, 5, 6} && record.start_plot == 12 &&
          record.name == "Peak" && record.fertility_added == 4, "ordinary volcano effects in order");
    trace.clear();
    m.TriggerNaturalWonderEvent(sites, {2, 0, -1, -1, 6}, record, f.rng);
    check(trace == std::vector<Id>{2, 3, 4, 5, 6} && record.current_plot == 12 &&
          record.name == "Wonder" && record.fertility_added == 8, "wonder effect accumulation");
    m.definitions[0].yields.clear();
    m.definitions[1].yields.clear();
    m.ApplyEvent(f.state, {1, 0, -1, 5}, 11, f.rng);
    m.ApplyEvent(f.state, {2, 0, -1, -1, 6}, 11, f.rng);
    check(m.history[0].name == "Peak" && m.history[1].name == "Wonder" &&
          f.rng.calls == 44, "volcano dispatch and no draws for empty damage collections");
}

void fertility() {
    Fixture f;
    auto& m = f.events;
    auto& data = f.map.features;
    f.defs.yields = {{1}, {2}};
    f.defs.features = PlotRows::features({{10}, {11}, {12}});
    data.fallback = {3, 2};
    m.effects.visible = [](Id plot) { return plot == 4; };
    int reports = 0;
    m.effects.report_yield = [&](Id plot, Id yield, Id amount) {
        check(plot == 4 && yield == 0 && data.GetPlotYield(4, 0) == 3 && amount == 2,
              "visible positive report before write");
        ++reports;
    };
    m.AddPlotYield(4, 0, 2);
    m.AddPlotYield(4, 1, -1);
    m.AddPlotYield(-1, 0, 1);
    m.AddPlotYield(5, 0, 1);
    check(reports == 1 && data.GetPlotYield(4, 0) == 5 && data.GetPlotYield(4, 1) == 1 &&
          data.GetPlotYield(5, 0) == 5 && data.GetPlotYield(3, 0) == 4, "fallback copied on first edit");

    m.definitions = {
        {.type=1, .effect_operator=floodplain, .yields={{-1, 0, 100}, {0, -1, 100}, {1, 0, 100}},
         .mitigated_yield_reduction=35},
        {.type=2, .effect_operator=volcano, .yields={{0, 1, 100, true}}},
        {.type=3, .effect_operator=feature, .yields={{1, 1, 100, false}}}
    };
    f.map.plots[8].feature = f.map.plots[13].feature = 0;
    Id added = 2;
    m.SpreadRiverYields(4, 1, true, added, f.rng);
    check(added == 3 && f.rng.calls == 3 && data.GetPlotYield(8, 1) == 3 &&
          data.GetPlotYield(13, 1) == 2, "flood draws before feature test and rejects equal roll");
    f.map.plots[7].feature = 1;
    f.map.plots[17].feature = 2;
    f.map.plots[6].terrain = 15;
    f.map.plots[11].impassable = true;
    f.atmosphere.removable_features.insert(0);
    std::vector<Id> changes;
    m.effects.feature_changed = [&](Id plot, Id type) {
        check(type == 1 && f.map.plots.at(plot).feature == 1 && data.GetPlotYield(plot, 0) == 4,
              "feature replacement before yield");
        changes.push_back(plot);
    };
    m.SpreadVolcanoYields(f.state.volcanoes, 5, 2, added, f.rng);
    check(changes == std::vector<Id>{13, 16} && added == 6 && f.rng.calls == 6 &&
          data.GetPlotYield(7, 0) == 5, "eruption checks terrain before draw and skips redundant writes");
    f.map.plots[7].feature = -1;
    m.SpreadNaturalWondersYields(f.state.volcanoes, 6, 3, added, f.rng);
    check(added == 9 && f.rng.calls == 9 && f.rng.seed == 0xaf5aad71 &&
          data.GetPlotYield(7, 1) == 3 && f.map.plots[7].feature == -1,
          "wonder grant with no feature replacement");
}

} // namespace

int main() {
    try {
        lifecycle();
        eligibility();
        weights();
        compilation();
        boundaries();
        sea_level();
        accidents();
        application();
        affected_cities();
        flooding();
        eruptions();
        fertility();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
