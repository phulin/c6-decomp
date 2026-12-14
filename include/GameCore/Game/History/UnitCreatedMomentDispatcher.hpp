#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class UnitCreatedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed990
    virtual ~UnitCreatedMomentDispatcher();
    // XP2 declaration 0x29f42a0
    static void Construct();
};

} // namespace GameCore::Game::History
