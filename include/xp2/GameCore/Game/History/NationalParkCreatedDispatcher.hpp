#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class NationalParkCreatedDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed830
    virtual ~NationalParkCreatedDispatcher();
    // XP2 declaration 0x29f27b0
    NationalParkCreatedDispatcher();
};

} // namespace xp2::GameCore::Game::History
