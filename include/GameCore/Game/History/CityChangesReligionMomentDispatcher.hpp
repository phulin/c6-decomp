#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class CityChangesReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5f0
    virtual ~CityChangesReligionMomentDispatcher();
    // XP2 declaration 0x29efc90
    static void Construct();
};

} // namespace GameCore::Game::History
