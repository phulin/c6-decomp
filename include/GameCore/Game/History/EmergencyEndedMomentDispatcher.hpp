#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class EmergencyEndedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed730
    virtual ~EmergencyEndedMomentDispatcher();
    // XP2 declaration 0x29f18d0
    static void Construct();
};

} // namespace GameCore::Game::History
