#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class DiplomaticVPChanged : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6d0
    virtual ~DiplomaticVPChanged();
    // XP2 declaration 0x29f11a0
    static void Construct();
};

} // namespace GameCore::Game::History
