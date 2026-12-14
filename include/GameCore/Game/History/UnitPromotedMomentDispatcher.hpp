#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/History/Manager.hpp"

namespace GameCore::Game::History {

class UnitPromotedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed930
    virtual ~UnitPromotedMomentDispatcher();
    // XP2 declaration 0x29f3c70
    static void Construct();
};

} // namespace GameCore::Game::History
