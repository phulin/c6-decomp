#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class CombatOccurredMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6b0
    virtual ~CombatOccurredMomentDispatcher();
    // XP2 declaration 0x29f1050
    CombatOccurredMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
