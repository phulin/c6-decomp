#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class ProjectCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed850
    virtual ~ProjectCompletedMomentDispatcher() = default;
    // XP2 declaration 0x29e69a0
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
