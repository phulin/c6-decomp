#pragma once

// ResourceGenerator.lua.

#include "Host/Scripting/Maps/Utilities.hpp"

namespace Host::Scripting::Maps {

struct ResourceArguments {
    int waterLuxuries = 3;
    std::optional<int> resources;
    int startConfiguration = 2;
};

void PlaceResources(Script& script, const ResourceArguments& arguments);

} // namespace Host::Scripting::Maps
