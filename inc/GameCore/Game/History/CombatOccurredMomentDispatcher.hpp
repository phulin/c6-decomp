#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class CombatOccurredMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6b0
    virtual ~CombatOccurredMomentDispatcher() = default;
    // XP2 declaration 0x29e5580
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
