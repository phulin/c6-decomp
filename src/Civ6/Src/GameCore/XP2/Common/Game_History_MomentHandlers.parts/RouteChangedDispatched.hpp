#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class RouteChangedDispatched : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed8d0
    virtual ~RouteChangedDispatched() = default;
    // XP2 declaration 0x29e6f00
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
