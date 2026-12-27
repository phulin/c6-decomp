#pragma once

#include "Libraries.hpp"

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.hpp"
#include "GameCore/PlayerTypes.hpp"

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
