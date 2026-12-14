#pragma once

#include "xp2/types.hpp"
#include "c6/blocking.hpp"

namespace GameCore::AI {

class AiTarget {
public:
    // XP2 declaration 0x20e2ed0
    AiTarget(const GameCore::AI::AiTarget &);
    // XP2 declaration 0x20e30d0
    AiTarget(GameCore::AI::AiTarget &&);
    // XP2 declaration 0x21a86f0
    AiTarget();
private:
    GameCore::AI::AiTargetType TargetType;  // 0x0
    GameCore::PlotCoord Location;  // 0x4
    GameCore::Player::ComponentID TargetId;  // 0x10
    int TargetRange;  // 0x18
    int TargetPriority;  // 0x1c
    bool RefreshLocation;  // 0x20
    bool RefreshPriority;  // 0x21
    bool IsCurrentlyVisible;  // 0x22
};

} // namespace GameCore::AI
