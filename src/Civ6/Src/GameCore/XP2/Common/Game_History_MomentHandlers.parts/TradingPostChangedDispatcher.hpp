#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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
