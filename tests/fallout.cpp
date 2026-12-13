#include "c6/fallout.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <tuple>

namespace {
using namespace c6;
using namespace c6::world;

void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

void test_plots() {
    Map map{3, 2, true, false};
    Fallout f{map};
    FalloutPlot blank;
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
    Map map{3, 2, false, false};
    Fallout f{map};
    f.OnMapInitialized();
    Reactor blank;
    check(blank.plot == -1 && blank.owner == -1 && !blank.age && blank.last_accident == -1,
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
    check(f.GetReactorCount() == 2 && f.GetReactorByIndex(0)->owner == 0 &&
          f.GetReactorAge(2) == 1, "erase first duplicate only");
    f.AddFallout(2, 1);
    f.Reset();
    check(f.HasFallout(2) && !f.HasNuclearReactor(2) && f.GetReactorCount() == 0, "reset scope");
}
}

int main() {
    try {
        test_plots();
        test_reactors();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Instance
// XP2 test 0x29aacc0
void test_0x29aacc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aacc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Fallout::Manager
// XP2 test 0x29a8210
void test_0x29a8210() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8210";
}
// XP2 test 0x29a8230
void test_0x29a8230() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8230";
}
// XP2 test 0x29a8250
void test_0x29a8250() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8250";
}
// XP2 test 0x29a82d0
void test_0x29a82d0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a82d0";
}
// XP2 test 0x29a8340
void test_0x29a8340() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8340";
}
// XP2 test 0x29a84b0
void test_0x29a84b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a84b0";
}
// XP2 test 0x29a8510
void test_0x29a8510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8510";
}
// XP2 test 0x29a8530
void test_0x29a8530() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8530";
}
// XP2 test 0x29a8620
void test_0x29a8620() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8620";
}
// XP2 test 0x29aa2c0
void test_0x29aa2c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aa2c0";
}
// XP2 test 0x29aa440
void test_0x29aa440() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aa440";
}
// XP2 test 0x29aa450
void test_0x29aa450() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aa450";
}
// XP2 test 0x29a9110
void test_0x29a9110() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a9110";
}
// XP2 test 0x29a9cc0
void test_0x29a9cc0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a9cc0";
}
// XP2 test 0x29aa4c0
void test_0x29aa4c0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aa4c0";
}
// XP2 test 0x29a94b0
void test_0x29a94b0() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a94b0";
}
// XP2 test 0x29a8660
void test_0x29a8660() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29a8660";
}
// XP2 test 0x29aa510
void test_0x29aa510() {
    // Arrange a direct call and check return, state, effects and RNG.
    throw "TODO: verify 0x29aa510";
}
#endif // XP2 scaffold
