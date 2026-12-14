#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class UnitTourismBombMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed9b0
    virtual ~UnitTourismBombMomentDispatcher();
    // XP2 declaration 0x29f47e0
    static void Construct();
};

} // namespace GameCore::Game::History
