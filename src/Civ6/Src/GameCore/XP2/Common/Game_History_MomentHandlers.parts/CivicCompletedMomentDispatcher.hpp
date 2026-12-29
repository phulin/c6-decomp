#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"

namespace GameCore::Game::History {

class CivicCompletedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed670
    virtual ~CivicCompletedMomentDispatcher() = default;
    // XP2 declaration 0x29e51c0
    virtual bool Initialize();
    // XP2 declaration 0x29e5230
    virtual void OnSignal(GameCore::Player::Instance * player, GameCore::CivicTypes eCivic);
};

} // namespace GameCore::Game::History
