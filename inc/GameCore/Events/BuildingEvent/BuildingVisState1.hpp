#pragma once

#include "Libraries.hpp"

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/RevealedState.hpp"

namespace GameCore::Events::BuildingEvent {

struct BuildingVisState1 {
    GameCore::BuildingTypes eBuilding;
    GameCore::RevealedState eVisState;
    int iPercentComplete;
    bool bPillaged;
};

} // namespace GameCore::Events::BuildingEvent
