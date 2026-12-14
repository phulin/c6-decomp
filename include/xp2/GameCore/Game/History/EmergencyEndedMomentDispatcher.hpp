#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class EmergencyEndedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed730
    virtual ~EmergencyEndedMomentDispatcher();
    // XP2 declaration 0x29f18d0
    EmergencyEndedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
