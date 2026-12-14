#pragma once

#include "xp2/types.hpp"
#include "c6/history/history.hpp"

namespace GameCore::Game::History {

class ReligionFoundedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed890
    virtual ~ReligionFoundedMomentDispatcher();
    // XP2 declaration 0x29f2f50
    static void Construct();
};

} // namespace GameCore::Game::History
