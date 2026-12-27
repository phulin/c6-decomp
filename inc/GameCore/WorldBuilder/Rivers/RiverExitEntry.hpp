#pragma once

#include "Libraries.hpp"

#include "GameCore/WorldBuilder/Rivers/RiverLocation.hpp"

namespace GameCore::WorldBuilder::Rivers {

struct RiverExitEntry {
    int riverID;
    GameCore::WorldBuilder::Rivers::RiverLocation kLocation;
    RiverExitEntry();
    // XP2 declaration 0x2d72480
    RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation);
};

} // namespace GameCore::WorldBuilder::Rivers
