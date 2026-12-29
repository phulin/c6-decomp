#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class TechCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed8f0
    virtual ~TechCompletedMomentDispatcher();
    // XP2 declaration 0x29e6ff0
    virtual bool Initialize();
    // XP2 declaration 0x29e7060
    virtual void OnSignal(GameCore::Player::Instance * player, GameCore::TechTypes eTech);
};

} // namespace GameCore::Game::History
