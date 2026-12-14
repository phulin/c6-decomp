#pragma once

#include "xp2/types.hpp"

namespace GameCore::WorldBuilder::Rivers {

class RiverExitEntry {
public:
    // XP2 declaration 0x2d72480
    RiverExitEntry(int theRiverID, GameCore::WorldBuilder::Rivers::RiverLocation theLocation);
private:
    int riverID;  // 0x0
    xp2::Type<"GameCore::WorldBuilder::Rivers::RiverLocation"> kLocation;  // 0x4
};

} // namespace GameCore::WorldBuilder::Rivers
