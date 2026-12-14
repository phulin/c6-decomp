#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class GovernorPromotedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7b0
    virtual ~GovernorPromotedMomentDispatcher();
    // XP2 declaration 0x29f1f00
    static void Construct();
};

} // namespace GameCore::Game::History
