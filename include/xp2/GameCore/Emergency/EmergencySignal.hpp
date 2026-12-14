#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Emergency {

class EmergencySignal {
public:
    // XP2 declaration 0x293a520
    EmergencySignal();
private:
    GameCore::PlayerTypes eTarget;  // 0x0
    GameCore::EmergencyTypes eEmergency;  // 0x4
    int iStartingTurn;  // 0x8
    GameCore::PlayerTypes ePlayer;  // 0xc
    GameCore::Events::EventTypes eEvent;  // 0x10
};

} // namespace xp2::GameCore::Emergency
