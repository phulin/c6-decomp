#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class UnitCreatedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed990
    virtual ~UnitCreatedMomentDispatcher();
    // XP2 declaration 0x29f42a0
    static void Construct();
};

} // namespace GameCore::Game::History
