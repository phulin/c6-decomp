#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Combat { struct Results; }

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29f1050 0x29ed6b0
struct CombatOccurredMomentDispatcher : IHistoricMomentDispatcher {
    using IHistoricMomentDispatcher::IHistoricMomentDispatcher;
    struct Support {
        Simulation::History::Id unit = -1, ability = -1;
    };
    Support general{}, admiral{}, comandante{};

    bool Initialize() override;
    void OnSignal(const GameCore::Combat::Results&) const;
};

} // namespace GameCore::Game::History
