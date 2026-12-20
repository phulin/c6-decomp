#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Events::BuildingEvent {

// GameCore_Events.h:525
struct BuildingVisState1 {
    BuildingTypes eBuilding;
    RevealedState eVisState;
    int iPercentComplete;
    bool bPillaged;
};

static_assert(sizeof(BuildingVisState1) == 16);

} // namespace GameCore::Events::BuildingEvent
