#pragma once

#include "Libraries.hpp"

#include "GameCore/PlotCoord.hpp"

namespace GameCore::Unit::Operations {

struct ProcessingData {
    int iSteps;
    int iETA;
    GameCore::PlotCoord kLastValidLocation;
    bool bDone;
    bool bSegmentDone;
    bool bAction;
    bool bTeleported;
    // XP2 declaration 0x2da3200
    ProcessingData();
};

} // namespace GameCore::Unit::Operations
