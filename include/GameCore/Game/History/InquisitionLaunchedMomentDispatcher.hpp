#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class InquisitionLaunchedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed810
    virtual ~InquisitionLaunchedMomentDispatcher();
    // XP2 declaration 0x29f2540
    static void Construct();
};

} // namespace GameCore::Game::History
