#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class ProjectCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed850
    virtual ~ProjectCompletedMomentDispatcher();
    // XP2 declaration 0x29f2a80
    ProjectCompletedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
