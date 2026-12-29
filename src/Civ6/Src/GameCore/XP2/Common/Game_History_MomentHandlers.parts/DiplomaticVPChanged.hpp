#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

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
