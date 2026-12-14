#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class DiplomaticVPChanged : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6d0
    virtual ~DiplomaticVPChanged();
    // XP2 declaration 0x29f11a0
    DiplomaticVPChanged();
};

} // namespace xp2::GameCore::Game::History
