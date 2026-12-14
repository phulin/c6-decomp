#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class GameEraChangedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed750
    virtual ~GameEraChangedMomentDispatcher();
    // XP2 declaration 0x29f1b40
    static void Construct();
};

} // namespace GameCore::Game::History
