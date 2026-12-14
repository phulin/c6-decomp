#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class HeroExpired : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed530
    virtual ~HeroExpired();
    // XP2 declaration 0x29ee900
    static void Construct();
};

} // namespace GameCore::Game::History
