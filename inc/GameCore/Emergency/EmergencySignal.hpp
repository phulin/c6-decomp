#pragma once

#include "Libraries.hpp"

namespace GameCore::Emergency { class Instance; }

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/Events/EventTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Emergency {

class EmergencySignal {
public:
    GameCore::PlayerTypes eTarget;
    GameCore::EmergencyTypes eEmergency;
    int iStartingTurn;
    GameCore::PlayerTypes ePlayer;
    GameCore::Events::EventTypes eEvent;
    // XP2 declaration 0x293a520
    EmergencySignal() = default;
    // XP2 declaration 0x2939020
    EmergencySignal(const GameCore::PlayerTypes ePlayer, const GameCore::Emergency::Instance * pInstance, const GameCore::Events::EventTypes eEvent);
};

} // namespace GameCore::Emergency
