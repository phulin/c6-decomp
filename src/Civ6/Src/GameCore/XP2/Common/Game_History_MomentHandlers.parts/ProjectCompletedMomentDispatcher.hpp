#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class ProjectCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed850
    virtual ~ProjectCompletedMomentDispatcher() = default;
    // XP2 declaration 0x29e69a0
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
