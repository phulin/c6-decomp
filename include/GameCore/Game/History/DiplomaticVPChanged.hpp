#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class DiplomaticVPChanged : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6d0
    virtual ~DiplomaticVPChanged();
    // XP2 declaration 0x29f11a0
    static void Construct();
};

} // namespace GameCore::Game::History
