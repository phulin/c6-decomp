#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class BeliefAddedToReligionMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed590
    virtual ~BeliefAddedToReligionMomentDispatcher();
    // XP2 declaration 0x29ef420
    BeliefAddedToReligionMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
