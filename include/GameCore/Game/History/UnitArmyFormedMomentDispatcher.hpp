#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class UnitArmyFormedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed950
    virtual ~UnitArmyFormedMomentDispatcher();
    // XP2 declaration 0x29f3dc0
    static void Construct();
};

} // namespace GameCore::Game::History
