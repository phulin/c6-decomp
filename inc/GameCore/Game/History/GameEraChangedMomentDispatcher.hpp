#pragma once

#include "Libraries.hpp"

#include "GameCore/EraTypes.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"

namespace GameCore::Game::History {

class GameEraChangedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed750
    virtual ~GameEraChangedMomentDispatcher() = default;
    // XP2 declaration 0x29e5dd0
    virtual bool Initialize();
    // XP2 declaration 0x29e5e40
    virtual void OnSignal(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
};

} // namespace GameCore::Game::History
