#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/RandomEventTypes.hpp"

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
