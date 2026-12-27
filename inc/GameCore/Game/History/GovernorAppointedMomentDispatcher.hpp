#pragma once

#include "Libraries.hpp"

namespace GameCore::Governor { class Instance; }

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class GovernorAppointedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed7d0
    virtual ~GovernorAppointedMomentDispatcher() = default;
    // XP2 declaration 0x29e6340
    virtual bool Initialize();
    // XP2 declaration 0x29e63b0
    virtual void OnSignal(const GameCore::Governor::Instance * guvna);
};

} // namespace GameCore::Game::History
