#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class HeroExpired : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed530
    virtual ~HeroExpired();
    // XP2 declaration 0x29ee900
    HeroExpired();
};

} // namespace xp2::GameCore::Game::History
