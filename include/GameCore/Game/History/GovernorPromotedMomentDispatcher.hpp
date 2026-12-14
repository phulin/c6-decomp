#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class GovernorPromotedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7b0
    virtual ~GovernorPromotedMomentDispatcher();
    // XP2 declaration 0x29f1f00
    static void Construct();
};

} // namespace GameCore::Game::History
