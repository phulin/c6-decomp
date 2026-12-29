#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/WorldBuilder_RiverUtilities.parts/RiverLocation.hpp"

namespace GameCore::WorldBuilder::Rivers {

struct RiverExitEntry {
    int riverID;
    GameCore::WorldBuilder::Rivers::RiverLocation kLocation;
    RiverExitEntry();
    // XP2 declaration 0x2d72480
    RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation);
};

} // namespace GameCore::WorldBuilder::Rivers
