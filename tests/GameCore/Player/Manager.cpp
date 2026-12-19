#include "GameCore/Player/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "Simulation/AutoplayEffects.hpp"

#include <stdexcept>

void player_manager_observer_tests() {
    const auto check = [](bool ok, const char* what) {
        if (!ok) throw std::runtime_error(what);
    };
    const GameCore::Player::Manager none;
    check(!none.ObserverCanSeePlayer(GameCore::PlayerTypes(0)) &&
          !none.ObserverCanSeePlayer(GameCore::PlayerTypes(1)),
          "default observer sees nobody");
    const GameCore::Player::Manager single{GameCore::PlayerTypes(2)};
    check(!single.ObserverCanSeePlayer(GameCore::PlayerTypes(0)) &&
          single.ObserverCanSeePlayer(GameCore::PlayerTypes(2)),
          "single player observer sees only matching player");
    const GameCore::Player::Manager all{GameCore::PlayerTypes(1000)};
    check(all.ObserverCanSeePlayer(GameCore::PlayerTypes(0)) &&
          all.ObserverCanSeePlayer(GameCore::PlayerTypes(5)),
          "observer sentinel 1000 sees all players");

    GameCore::Player::Manager manager{GameCore::PlayerTypes(1)};
    GameCore::Configuration::Game::Instance config;
    GameCore::Phase::Processor processor;
    Simulation::AutoplayEffects hooks{&config};
    int control_calls = 0;
    int swap_calls = 0;
    hooks.control_changed = [&](int id) {
        ++control_calls;
        check(config.slots[id].status == 4 && processor.slot_status[id] == 4, "observer slot status written");
    };
    hooks.swap_visibility = [&](int) { ++swap_calls; };

    for (int id : {0, 1, 2}) {
        processor.players[id].valid = true;
        processor.players[id].human = (id != 2);
        processor.players[id].alive = (id == 0);
        config.slots[id].SetAsHuman();
    }
    config.slots[2].SetAsAI();
    processor.local_player = 1;
    processor.local_observer = 1;

    manager.SetAsObserver(GameCore::PlayerTypes(0), processor, hooks);
    manager.SetAsObserver(GameCore::PlayerTypes(2), processor, hooks);
    check(control_calls == 0 && swap_calls == 0 && !processor.NeedsUpdate(),
          "alive human and dead AI are ignored by SetAsObserver");

    processor.players[1].active = true;
    manager.SetAsObserver(GameCore::PlayerTypes(1), processor, hooks);
    check(control_calls == 1 && swap_calls == 1 && processor.local_observer == 1000 &&
          manager.ObserverCanSeePlayer(GameCore::PlayerTypes(0)) &&
          manager.ObserverCanSeePlayer(GameCore::PlayerTypes(4)),
          "dead local human converts to observer and sets observer 1000");

    processor.players[3].valid = true;
    processor.players[3].human = true;
    processor.players[3].alive = false;
    processor.players[3].active = true;
    processor.local_observer = 3;
    manager.SetAsObserver(GameCore::PlayerTypes(3), processor, hooks);
    check(control_calls == 2 && swap_calls == 1 && processor.local_observer == 3 &&
          processor.NeedsUpdate(),
          "dead non-local human updates slot and processor without swapping local observer");
}

// XP2 test 0x2667930 Manager::GetLocalObserver
// XP2 test 0x2b52d80 Manager::InitializeLocalObserver
// XP2 test 0x2b52e00 Manager::GetCivilizationName
