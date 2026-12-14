#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class InquisitionLaunchedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed810
    virtual ~InquisitionLaunchedMomentDispatcher();
    // XP2 declaration 0x29f2540
    static void Construct();
};

} // namespace GameCore::Game::History
