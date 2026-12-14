#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace xp2::GameCore::Game::History {

class UnitPromotedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed930
    virtual ~UnitPromotedMomentDispatcher();
    // XP2 declaration 0x29f3c70
    UnitPromotedMomentDispatcher();
};

} // namespace xp2::GameCore::Game::History
