#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class WorldCongressResolutionBidSuccessful : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed9d0
    virtual ~WorldCongressResolutionBidSuccessful();
    // XP2 declaration 0x29e81a0
    virtual bool Initialize();
    // XP2 declaration 0x29e8210
    virtual void OnSignal(GameCore::Congress::Manager & kCongress, const GameCore::Congress::Resolution & kResolution, GameCore::PlayerTypes eWinningPlayer);
};

} // namespace GameCore::Game::History
