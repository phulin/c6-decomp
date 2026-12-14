#pragma once

#include "GameCore/Map/IInstance.hpp"

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20e2ed0 (implicit copy constructor)
// Linux XP2 RVA 0x20e30d0 (implicit move constructor)
class AiTarget {
public:
    AiTarget();
    GameCore::AI::AiTargetType TargetType;  // 0x0
    Simulation::PlotCoord Location;  // 0x4
    GameCore::Player::ComponentID TargetId;  // 0x10
    int TargetRange;  // 0x18
    int TargetPriority;  // 0x1c
    bool RefreshLocation;  // 0x20
    bool RefreshPriority;  // 0x21
    bool IsCurrentlyVisible;  // 0x22
};

} // namespace GameCore::AI
