#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class GovernmentEnactedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed770
    virtual ~GovernmentEnactedMomentDispatcher() = default;
    // XP2 declaration 0x29e5f90
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
