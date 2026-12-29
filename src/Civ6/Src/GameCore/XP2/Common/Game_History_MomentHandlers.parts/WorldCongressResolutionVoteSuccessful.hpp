#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Congress { class Manager; }
namespace GameCore::Congress { class Resolution; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class WorldCongressResolutionVoteSuccessful : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed9f0
    virtual ~WorldCongressResolutionVoteSuccessful();
    // XP2 declaration 0x29e82b0
    virtual bool Initialize();
    // XP2 declaration 0x29e8320
    virtual void OnSignal(GameCore::Congress::Manager & kCongress, const GameCore::Congress::Resolution & kResolution);
};

} // namespace GameCore::Game::History
