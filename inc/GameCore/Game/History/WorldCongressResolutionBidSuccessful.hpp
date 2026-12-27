#pragma once

#include "Libraries.hpp"

namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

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
