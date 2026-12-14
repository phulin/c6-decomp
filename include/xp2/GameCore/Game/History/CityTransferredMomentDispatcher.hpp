#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class CityTransferredMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed650
    virtual ~CityTransferredMomentDispatcher();
    // XP2 declaration 0x29f07b0
    CityTransferredMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
