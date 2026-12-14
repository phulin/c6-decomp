#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class CivicCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed670
    virtual ~CivicCompletedMomentDispatcher();
    // XP2 declaration 0x29f0a20
    CivicCompletedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
