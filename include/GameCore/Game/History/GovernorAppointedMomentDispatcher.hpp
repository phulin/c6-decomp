#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class GovernorAppointedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7d0
    virtual ~GovernorAppointedMomentDispatcher();
    // XP2 declaration 0x29f2170
    static void Construct();
};

} // namespace GameCore::Game::History
