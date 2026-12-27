#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History {

class TradingPostChangedDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed910
    virtual ~TradingPostChangedDispatcher();
    // XP2 declaration 0x29e7240
    virtual bool Initialize();
    // XP2 declaration 0x29e72b0
    virtual void OnSignal(const GameCore::City::Instance & kTradingPostCity, GameCore::PlayerTypes eTradingPostOwner, bool bTradingPostConstructed);
};

} // namespace GameCore::Game::History
