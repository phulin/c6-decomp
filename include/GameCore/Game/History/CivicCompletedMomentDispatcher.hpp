#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class CivicCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed670
    virtual ~CivicCompletedMomentDispatcher();
    // XP2 declaration 0x29f0a20
    static void Construct();
};

} // namespace GameCore::Game::History
