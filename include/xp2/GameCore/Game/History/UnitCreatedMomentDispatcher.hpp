#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class UnitCreatedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed990
    virtual ~UnitCreatedMomentDispatcher();
    // XP2 declaration 0x29f42a0
    UnitCreatedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
