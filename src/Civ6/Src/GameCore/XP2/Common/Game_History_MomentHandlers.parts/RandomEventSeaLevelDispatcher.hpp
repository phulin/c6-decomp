#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class RandomEventSeaLevelDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed870
    virtual ~RandomEventSeaLevelDispatcher();
    // XP2 declaration 0x29e6b80
    virtual bool Initialize();
    // XP2 declaration 0x29e6bf0
    virtual void OnSignal(GameCore::RandomEventTypes eRandomEvent);
};

} // namespace GameCore::Game::History
