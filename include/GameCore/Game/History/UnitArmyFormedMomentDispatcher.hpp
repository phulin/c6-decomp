#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class UnitArmyFormedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed950
    virtual ~UnitArmyFormedMomentDispatcher();
    // XP2 declaration 0x29f3dc0
    static void Construct();
};

} // namespace GameCore::Game::History
