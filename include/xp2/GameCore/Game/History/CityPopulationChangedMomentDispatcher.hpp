#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class CityPopulationChangedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed610
    virtual ~CityPopulationChangedMomentDispatcher();
    // XP2 declaration 0x29f01e0
    CityPopulationChangedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
