#include "Simulation/Religion/City.hpp"
#include "GameComponentFixture.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"

#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace Simulation;
using namespace Simulation::World;

void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

void test_lifecycle() {
    Test::ConstructionFixture f;
    GameCore::Map::Instance initialized{f.map, f.world};
    auto& signal = f.game.GetSignals().map_initialized;
    const auto draws = f.gameplay.GetCallCount();
    Components::Context context;
    GameCore::XP2::Game::Instance registry{context, [](auto, auto) -> Components::Factory {
        return [] { return std::make_unique<Components::Component>(); };
    }};
    registry.resolve_game = Simulation::Test::GameFactory;
    registry.RegisterComponents();
    check(registry.fallout_index == 8 && registry.fallout_hash == GameCore::Utilities::MakeHash("FalloutManager") &&
          !GameCore::Game::Fallout::Manager::Get(registry) && !GameCore::Game::Fallout::Manager::Edit(registry) && !GameCore::Game::Fallout::Manager::GetInstance(registry),
          "stock registration before creation");
    GameCore::Game::Fallout::Manager::RegisterComponent(registry, "FalloutManager", [&] {
        return GameCore::Game::Fallout::Manager::CreateComponent(f.map, f.game).release();
    });
    registry.resolve_map = Simulation::Test::MapFactory;
    registry.CreateComponents();
    auto* m = GameCore::Game::Fallout::Manager::Edit(registry);
    check(m && GameCore::Game::Fallout::Manager::Get(registry) == m && GameCore::Game::Fallout::Manager::GetInstance(registry) == m &&
          registry.GetComponentByIndex(8) == m && !m->parent && m->game == &f.game && &m->map == &f.map &&
          m->plots.empty() && m->reactors.empty() && m->GetFalloutDamageOverride() == -1 &&
          signal.GetSubscriptionCount() == 0, "factory defaults and shared component identity");

    m->AddNuclearReactor(4, 2);
    m->SetFalloutDamageOverride(9);
    m->plots.resize(1);
    m->plots[0].turns = 5;
    std::vector<int> order;
    auto before = signal.Subscribe([&](GameCore::Map::Instance*) { order.push_back(m->GetFalloutTurnsRemaining(0)); });
    m->Initialize(&registry);
    check(signal.GetSubscriptionCount() == 2 && m->plots.size() == 1 && m->HasFallout(0), "deferred plot initialization");
    auto after = signal.Subscribe([&](GameCore::Map::Instance*) { order.push_back(m->GetFalloutTurnsRemaining(0)); });
    signal.Dispatch(&initialized);
    check(order == std::vector<int>{5, 0} && std::ssize(m->plots) == f.map.GetPlotCount() &&
          m->plots[0].prevents_work && m->GetFalloutDamageOverride() == 9 && m->HasNuclearReactor(4),
          "map reset between listeners preserves manager state");
    m->AddFallout(0, 3);
    m->SetFalloutPreventsWork(0, false);
    m->UpdateFallout();
    m->UpdateNuclearReactorStatus();
    signal.Dispatch(&initialized);
    check(order == std::vector<int>{5, 0, 2, 0} && m->plots[0].prevents_work &&
          m->GetReactorAge(4) == 1, "second map dispatch after a turn");

    m->Uninitialize();
    check(signal.GetSubscriptionCount() == 2 && m->plots.empty() && m->GetReactorAge(4) == 1 &&
          m->GetFalloutDamageOverride() == 9, "teardown scope");
    m->Uninitialize();
    signal.Dispatch(&initialized);
    check(signal.GetSubscriptionCount() == 2 && m->plots.empty() && order == std::vector<int>{5, 0, 2, 0, -1, -1},
          "unsubscribed manager skips later map dispatch");
    m->Initialize(&registry);
    signal.Dispatch(&initialized);
    check(signal.GetSubscriptionCount() == 3 && m->GetFalloutTurnsRemaining(0) == 0, "manager can subscribe again");
    registry.UninitializeComponents();
    check(signal.GetSubscriptionCount() == 2 && m->plots.empty(), "virtual component teardown");

    {
        GameCore::Game::Fallout::Manager standalone{f.map};
        check(!standalone.parent && standalone.plots.empty() && standalone.reactors.empty() &&
              standalone.GetFalloutDamageOverride() == -1, "standalone defaults");
        standalone.game = &f.game;
        standalone.Initialize();
        check(signal.GetSubscriptionCount() == 3, "outstanding subscription");
    }
    check(signal.GetSubscriptionCount() == 2, "destructor releases handle");
    std::unique_ptr<GameCore::Game::Component::IInstance> owned = GameCore::Game::Fallout::Manager::CreateComponent(f.map, f.game);
    owned->Initialize(&registry);
    check(signal.GetSubscriptionCount() == 3, "heap subscription");
    owned.reset();
    check(signal.GetSubscriptionCount() == 2 && f.gameplay.GetCallCount() == draws, "deleting destructor without RNG");
}

void test_snapshots() {
    Simulation::Map::LiveCityMap map{2, 1, false, false};
    GameCore::Game::Fallout::Manager f{map};
    GameCore::Game::Fallout::Instance copy[3];
    copy[0].turns = copy[1].turns = copy[2].turns = -8;
    f.GetFalloutData(copy, 3);
    check(copy[0].turns == -8, "empty plot list");
    f.OnMapInitialized();
    f.SetFalloutPreventsWork(0, false);
    f.SetFalloutTurnsRemaining(1, 8);
    f.GetFalloutData(nullptr, 2);
    f.GetFalloutData(copy, 0);
    check(copy[0].turns == -8, "zero buffer");
    f.GetFalloutData(copy, 1);
    check(copy[0].turns == 0 && !copy[0].prevents_work && copy[1].turns == -8,
          "short buffer includes inactive work flag");
    f.GetFalloutData(copy, 3);
    f.RemoveFallout(1);
    check(copy[1].turns == 8 && copy[1].prevents_work && copy[2].turns == -8,
          "independent copy preserves excess buffer");

    std::vector<Reactor> data(3);
    f.AddNuclearReactor(1, 2);
    f.SetReactorAccidentTurn(1, 11);
    f.UpdateNuclearReactorStatus();
    f.AddNuclearReactor(1, 3);
    f.GetReactorData(data);
    f.Reset();
    check(data.size() == 2 && data[0].owner == GameCore::PlayerTypes{2} && data[0].last_accident == 11 && data[0].age == 1 &&
          data[1].plot == 1 && data[1].owner == GameCore::PlayerTypes{3} && data[1].age == 0, "ordered independent reactor copy");
    f.GetReactorData(data);
    check(data.empty(), "empty snapshot replaces all entries");
}

void test_city_age() {
    Test::ConstructionFixture f;
    GameCore::Game::Fallout::Manager m{f.map};
    auto& entries = f.city.buildings.entries;
    entries.resize(6);
    entries[0].location = 8;
    entries[1].location = 8;
    entries[2].location = -2;
    entries[3].location = 0;
    entries[4].location = 8;
    m.AddNuclearReactor(8, 1);
    m.UpdateNuclearReactorStatus();
    check(!m.GetReactorAge(nullptr) && !m.GetReactorAge(&f.city), "null city or no definitions");
    m.buildings = {{true, 4}, {false, 1}, {true, {}}, {true, 3}, {true, 2}};
    check(!m.GetReactorAge(&f.city), "first placed reactor stops lookup even without an age record");
    m.AddNuclearReactor(0, 0);
    m.UpdateNuclearReactorStatus();
    check(m.GetReactorAge(&f.city) == 1, "base definition order and plot zero");
    entries[3].location = -1;
    check(m.GetReactorAge(&f.city) == 2, "unplaced buildings skipped");
    entries[4].location = -1;
    check(!m.GetReactorAge(&f.city), "no placed reactor");
}

void test_forecast() {
    Test::ConstructionFixture f;
    GameCore::Game::Fallout::Manager m{f.map};
    m.buildings = {{true, 0}};
    f.city.buildings.entries[0].location = 3;
    m.AddNuclearReactor(3, 1);
    Simulation::Religion::Rules speed;
    speed.speed_percent = 150;
    using namespace Simulation::RandomEvents;
    std::vector<Definition> events{
        {.type = 0, .effect_operator = nuclear_accident, .severity = 2,
         .frequencies = {{1, 0.2f}, {1, 10.f}}, .min_turn_at_risk = 4},
        {.type = 1, .effect_operator = nuclear_accident, .severity = 3,
         .frequencies = {{2, 5.f}, {{}, 6.f}, {1, 0.125f}}, .min_turn_at_risk = 3},
        {.type = 2, .effect_operator = nuclear_accident, .severity = 1, .frequencies = {{1, 20.f}}},
        {.type = 3, .effect_operator = drought, .severity = 4, .frequencies = {{1, 10.f}}},
        {.type = 4, .effect_operator = nuclear_accident, .severity = 4, .frequencies = {{1, -2.f}}}
    };
    const auto draws = f.gameplay.GetCallCount();
    check(!m.GetChanceOfNuclearAccident(&f.city, 1, events, 1, speed), "new reactor");
    m.reactors[0].age = 3;
    check(!m.GetChanceOfNuclearAccident(&f.city, 2, events, 1, speed), "age cutoff and zero floor");
    m.reactors[0].age = 8;
    check(m.GetChanceOfNuclearAccident(&f.city, 2, events, 1, speed) == 135 &&
          m.GetChanceOfNuclearAccident(&f.city, 3, events, 1, speed) == 106,
          "maximum across events, first frequency, Q8 inverse speed and truncation");
    check(!m.GetChanceOfNuclearAccident(&f.city, 1, events, 0, speed) &&
          m.GetChanceOfNuclearAccident(&f.city, 2, events, 2, speed) == 4250 &&
          m.reactors[0].age == 8 && f.gameplay.GetCallCount() == draws,
          "realism match, no cap and no draws");
}

void test_plots() {
    Simulation::Map::LiveCityMap map{3, 2, true, false};
    GameCore::Game::Fallout::Manager f{map};
    GameCore::Game::Fallout::Instance blank;
    check(blank.turns == 0 && blank.prevents_work && !f.AddFallout(0, 3), "uninitialized map");
    f.OnMapInitialized();
    using Log = std::vector<std::tuple<char, int, int, bool>>;
    Log log;
    f.signal = [&](PlotCoord xy, int turns, bool work) {
        log.emplace_back('s', map.GetPlotIndex(xy), turns, work);
    };
    f.report_change = [&](PlotCoord xy, int turns, bool work) {
        log.emplace_back('c', map.GetPlotIndex(xy), turns, work);
    };
    f.revealed_state = [](int i) { return i == 3 ? 2 : 1; };
    f.report_visibility = [&](PlotCoord xy, int state) {
        log.emplace_back('v', map.GetPlotIndex(xy), state, false);
    };
    f.RemoveFallout(-1);
    f.SetFalloutTurnsRemaining(6, 2);
    f.SetFalloutPreventsWork(-1, false);
    check(!f.AddFallout(6, 1) && !f.AddFallout(-1, 1) && f.GetFalloutTurnsRemaining(6) == -1 &&
          !f.HasFallout(-1) && !f.HasFallout({2, 2}) && !f.GetFalloutPreventsWork(6) &&
          log.empty(), "invalid plot");
    f.SetFalloutPreventsWork(1, false);
    f.SetFalloutPreventsWork(1, false);
    check(f.AddFallout(3, 2) && f.AddFallout(1, 1) && f.AddFallout(3, 1) &&
          f.GetFalloutTurnsRemaining(3) == 2 && f.HasFallout({0, 1}) && f.HasFallout(1) &&
          !f.GetFalloutPreventsWork(1) && f.GetFalloutPreventsWork(3), "max duration and raw flag");
    check(log == Log{{'s',1,0,false},{'c',1,0,false},
                     {'s',3,2,true},{'c',3,2,true},{'v',3,2,false},
                     {'s',1,1,false},{'c',1,1,false},
                     {'s',3,2,true},{'c',3,2,true},{'v',3,2,false}}, "add visibility order");
    log.clear();
    f.UpdateFallout();
    check(log == Log{{'s',1,0,false},{'c',1,0,false},{'v',1,0,false},
                     {'s',3,1,true},{'c',3,1,true},{'v',3,2,false}} &&
          !f.HasFallout(1) && f.GetFalloutTurnsRemaining(3) == 1, "expiry visibility order");
    log.clear();
    f.SetFalloutTurnsRemaining(1, 3);
    f.SetFalloutTurnsRemaining(1, -4);
    f.RemoveFallout(3);
    check(log == Log{{'s',1,3,false},{'c',1,3,false},{'s',1,0,false},{'c',1,0,false},
                     {'s',3,0,true},{'c',3,0,true}} && !f.GetFalloutPreventsWork(3), "set and clear");
    f.AddFallout(1, 3);
    f.OnMapInitialized();
    check(f.plots.size() == 6 && !f.HasFallout(1) && f.plots[1].prevents_work, "map reset");
    f.base_damage = 30;
    check(f.GetFalloutDamage() == 30 && f.GetFalloutDamageOverride() == -1, "base damage");
    f.SetFalloutDamageOverride(0);
    check(f.GetFalloutDamage() == 0 && f.GetFalloutDamageOverride() == 0, "zero damage");
    f.SetFalloutDamageOverride(-2);
    check(f.GetFalloutDamage() == -2, "only -1 falls back");
}

void test_reactors() {
    Simulation::Map::LiveCityMap map{3, 2, false, false};
    GameCore::Game::Fallout::Manager f{map};
    f.OnMapInitialized();
    Reactor blank;
    check(blank.plot == -1 && blank.owner == GameCore::PlayerTypes{-1} && !blank.age && blank.last_accident == -1,
          "reactor defaults");
    f.AddNuclearReactor(-1, 1);
    f.AddNuclearReactor(1, -1);
    check(!f.HasNuclearReactor(1) && !f.GetReactorCount() && f.GetReactorAge(1) == 0, "invalid entries");
    f.AddNuclearReactor(2, 1);
    f.AddNuclearReactor(2, 0);
    f.AddNuclearReactor(7, 3);
    f.reactors.back().age = std::numeric_limits<int>::max();
    f.UpdateNuclearReactorStatus();
    f.SetReactorAccidentTurn(2, 13);
    check(f.GetReactorCount() == 3 && !f.GetReactorByIndex(-1) && !f.GetReactorByIndex(3) &&
          f.HasNuclearReactor(2) && f.GetReactorAge(2) == 1 && f.GetReactorByIndex(0)->last_accident == 13 &&
          f.GetReactorByIndex(1)->last_accident == -1 &&
          f.GetReactorAge(7) == std::numeric_limits<int>::min(), "ordered ageing and accident");
    f.buildings = {{false, 4}, {true, {}}, {true, 9}, {true, 10}};
    f.district_type = [](int) { return 5; };
    f.is_city = [](int) { return false; };
    std::vector<int> log;
    f.repair = [&](int i, int building) {
        check(i == 2 && !f.GetReactorAge(i), "reset before repair");
        log.push_back(building);
    };
    f.report_reset = [&](int plot) { log.push_back(plot); };
    f.ResetReactorAge(3);
    f.ResetReactorAge(2);
    f.ResetReactorAge(7);
    f.is_city = [](int) { return true; };
    f.ResetReactorAge(2);
    check(log == std::vector<int>{9, 2, 7, 2} && f.GetReactorByIndex(0)->last_accident == 13,
          "repair eligibility and reset reports");
    f.RemoveNuclearReactor(2);
    check(f.GetReactorCount() == 2 && f.GetReactorByIndex(0)->owner == GameCore::PlayerTypes{0} &&
          f.GetReactorAge(2) == 1, "erase first duplicate only");
    f.AddFallout(2, 1);
    f.Reset();
    check(f.HasFallout(2) && !f.HasNuclearReactor(2) && f.GetReactorCount() == 0, "reset scope");
}
}

int main() {
    try {
        test_lifecycle();
        test_snapshots();
        test_city_age();
        test_forecast();
        test_plots();
        test_reactors();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x29aacc0 Instance::toString

// XP2 test 0x29aa2c0 Manager::RestoreVisualState
// XP2 test 0x29aa440 Manager::InitializeVisualState
// XP2 test 0x29aa510 Manager::toString
