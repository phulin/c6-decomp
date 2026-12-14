#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class ReligionFoundedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed890
    virtual ~ReligionFoundedMomentDispatcher();
    // XP2 declaration 0x29f2f50
    static void Construct();
};

} // namespace GameCore::Game::History
