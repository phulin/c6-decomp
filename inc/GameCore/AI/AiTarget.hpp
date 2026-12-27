#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI {

struct AiTarget {
    GameCore::AI::AiTargetType TargetType;
    GameCore::PlotCoord Location;
    GameCore::Player::ComponentID TargetId;
    int TargetRange;
    int TargetPriority;
    bool RefreshLocation;
    bool RefreshPriority;
    bool IsCurrentlyVisible;
    // XP2 declaration 0x21a86f0
    AiTarget();
};

} // namespace GameCore::AI
