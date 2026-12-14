#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class TechCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed8f0
    virtual ~TechCompletedMomentDispatcher();
    // XP2 declaration 0x29f3780
    static void Construct();
};

} // namespace GameCore::Game::History
