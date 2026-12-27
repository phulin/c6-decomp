#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class ImprovementConstructedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7f0
    virtual ~ImprovementConstructedMomentDispatcher() = default;
    // XP2 declaration 0x29e6550
    virtual bool Initialize();
};

} // namespace GameCore::Game::History
