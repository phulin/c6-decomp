#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class CityChangesReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed5f0
    virtual ~CityChangesReligionMomentDispatcher();
    // XP2 declaration 0x29efc90
    static void Construct();
};

} // namespace GameCore::Game::History
