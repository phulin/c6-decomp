#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Combat { struct Results; }

namespace GameCore::Game::History {

struct CombatOccurredMomentDispatcher : IHistoricMomentDispatcher {
    struct Support {
        Simulation::History::Id unit = -1, ability = -1;
    };
    Support general{}, admiral{}, comandante{};

    bool Initialize();
    void OnSignal(const GameCore::Combat::Results&) const;

public:
    // XP2 declaration 0x29ed6b0
    void Destruct();
    // XP2 declaration 0x29f1050
    static void Construct();
};

} // namespace GameCore::Game::History
