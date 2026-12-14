#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class HeroCreated : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed4d0
    virtual ~HeroCreated();
    // XP2 declaration 0x29ee420
    static void Construct();
};

} // namespace GameCore::Game::History
