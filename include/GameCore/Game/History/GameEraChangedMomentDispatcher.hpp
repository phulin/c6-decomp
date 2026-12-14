#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class GameEraChangedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed750
    virtual ~GameEraChangedMomentDispatcher();
    // XP2 declaration 0x29f1b40
    static void Construct();
};

} // namespace GameCore::Game::History
