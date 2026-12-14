#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class TradingPostChangedDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed910
    virtual ~TradingPostChangedDispatcher();
    // XP2 declaration 0x29f39f0
    TradingPostChangedDispatcher();
};

} // namespace xp2::GameCore::Game::History
