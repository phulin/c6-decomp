#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Game::History {

class EmergencyEndedMomentDispatcher : public GameCore::Game::History::IHistoricMomentDispatcher {
public:
    // XP2 declaration 0x29ed730
    virtual ~EmergencyEndedMomentDispatcher() = default;
    // XP2 declaration 0x29e5ba0
    virtual bool Initialize();
    // XP2 declaration 0x29e5c10
    virtual void OnSignal(GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency, int iStartingTurn);
};

} // namespace GameCore::Game::History
