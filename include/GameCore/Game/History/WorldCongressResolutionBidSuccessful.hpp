#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class WorldCongressResolutionBidSuccessful : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed9d0
    virtual ~WorldCongressResolutionBidSuccessful();
    // XP2 declaration 0x29f4d30
    static void Construct();
};

} // namespace GameCore::Game::History
