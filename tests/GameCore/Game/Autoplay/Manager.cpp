#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Processor.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

namespace {
using namespace Simulation;

void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}

struct Fixture {
    GameCore::Phase::Processor game;
    GameCore::Configuration::Game::Instance config;
    AutoplayEffects hooks{&config};
    std::string log;
    Fixture() {
        for (int id : {1, 4}) {
            game.players[id].valid = game.players[id].alive = game.players[id].human = true;
            config.slots[id].SetAsHuman();
        }
        game.alive_order = {4, 1};
        hooks.control_changed = [&](int id) {
            check(config.slots[id].IsHuman() == game.players[id].human &&
                  game.slot_status[id] == config.slots[id].status, "control observer order");
            log += std::to_string(id);
        };
        hooks.local_changed = [&](int id) {
            check(game.local_player == id, "local ID before report");
            log += 'L';
        };
        hooks.restore_visibility = [&] { log += 'V'; };
        hooks.swap_visibility = [&](int old) {
            check(game.local_observer != old, "observer changed before swap");
            log += 'O';
        };
        hooks.script = [&](bool start) {
            check(start != game.autoplay.active, "script before active flag change");
            log += start ? '+' : '-';
        };
    }
};

void control() {
    Fixture f;
    auto& g = f.game;
    auto& h = f.hooks;
    g.PlayerTypeChanged(-1);
    g.SetAsHuman(1, h);
    g.SetAsAI(2, h);
    g.SetAsAI(1, h);
    check(f.log == "1" && !g.NeedsUpdate() && !g.players[1].human, "inactive control change");
    g.players[1].active = true;
    g.PlayerTypeChanged(1);
    check(g.NeedsUpdate(), "newly active AI needs an update");
    g.SetAsHuman(1, h);
    check(g.SetLocalPlayerTo(1, h) && g.local_observer == 1 && f.log == "11LV",
          "local observer follows local player");
    f.log.clear();
    g.SetNeedsUpdate(false);
    check(g.SetLocalPlayerToObserver(h) && g.local_player == 1 && !g.players[1].human &&
          g.NeedsUpdate() && f.log == "1", "observer conversion keeps ID");
    check(g.SetLocalPlayerAndObserver(4, -1, true, h) && g.local_observer == 4 &&
          g.SetLocalPlayerTo(4, h) && f.log == "1LV", "unchanged assignments are silent");
    h.visibility_messages_disabled = true;
    g.SetLocalPlayerAndObserver(-1, 8, true, h);
    check(g.SetLocalObserverTo(8, h) && g.SetLocalObserverTo(-1, h) && f.log == "1LV4VO",
          "report suppression still restores visibility");
}

void transitions() {
    Fixture f;
    auto& g = f.game;
    auto& a = g.autoplay;
    auto& h = f.hooks;
    g.local_player = 1;
    a.SetTurns(0);
    a.SetReturnAsPlayer(4);
    a.SetObserveAsPlayer(3);
    a.SetActive(true);
    a.Update(g, h);
    check(a.pending_change && !a.active && f.log.empty(), "wait for local activation");
    g.players[1].active = true;
    a.Update(g, h);
    check(a.active && a.pending_change && !a.pending_state && g.local_player == -1 &&
          g.local_observer == 3 && f.log == "1LV+", "zero turns queue a stop");
    a.Update(g, h);
    check(a.active && a.pending_change, "observer waits for end signal before stopping");
    a.end_turn_signaled = true;
    a.Update(g, h);
    check(!a.active && !a.end_turn_signaled && !a.pending_change &&
          g.local_player == 4 && g.local_observer == 4 && f.log == "1LV+LV-",
          "resume as living player");
    a.pending_change = true;
    a.CheckStateChange(g, h);
    check(!a.pending_change && f.log == "1LV+LV-", "consume matching pending flag");
}

void post_initialize() {
    Fixture f;
    auto& g = f.game;
    auto& a = g.autoplay;
    a.SetTurns(-1);
    a.SetActive(true);
    a.OnPostGameInitialize(false, g, f.hooks);
    check(a.active && !a.pending_change && f.log == "41+", "all human players in live order");
    a.SetActive(false);
    g.PostInitialize(true, f.hooks);
    check(!a.active && g.local_observer == 1000 && f.log == "41+O-", "missing resume player");
    f.hooks.script = [&](bool start) {
        check(start && !a.pending_change, "pending flag consumed before script");
        a.pending_state = false;
    };
    a.SetActive(true);
    a.Update(g, f.hooks);
    check(!a.active && !a.pending_change, "absent local player and script-updated request");
}
}

void player_manager_observer_tests();

int main() {
    try {
        control();
        transitions();
        post_initialize();
        player_manager_observer_tests();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
