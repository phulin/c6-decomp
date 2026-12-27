#pragma once

#include "Libraries.hpp"

#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Game::History {

class DiplomaticVPChanged : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed6d0
    virtual ~DiplomaticVPChanged() = default;
    // XP2 declaration 0x29e5740
    virtual bool Initialize();
    // XP2 declaration 0x29e57b0
    virtual void OnSignal(GameCore::PlayerTypes ePlayer, int iChange, bool bVictoryResolution);
};

} // namespace GameCore::Game::History
