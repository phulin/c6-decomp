#pragma once

// AssignStartingPlots.lua.

#include "Host/Scripting/Maps/Utilities.hpp"

namespace Host::Scripting::Maps {

struct StartArguments {
    int majorFertility = 0;
    int minorFertility = 0;
    // The percent of the map at each end where majors do not start.
    int minY = 0;
    int maxY = 0;
    // 1 is balanced, 2 standard and 3 legendary.
    int startConfiguration = 2;
    bool land = false;
};

void AssignStartingPlots(Script& script, const StartArguments& arguments);

} // namespace Host::Scripting::Maps
