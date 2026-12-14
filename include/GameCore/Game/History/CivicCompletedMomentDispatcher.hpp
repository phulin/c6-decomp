#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class CivicCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed670
    virtual ~CivicCompletedMomentDispatcher();
    // XP2 declaration 0x29f0a20
    static void Construct();
};

} // namespace GameCore::Game::History
