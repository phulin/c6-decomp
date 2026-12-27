#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class RouteChangedDispatched : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed8d0
    virtual ~RouteChangedDispatched() = default;
    // XP2 declaration 0x29e6f00
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
