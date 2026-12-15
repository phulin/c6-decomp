#pragma once

namespace Simulation::Components {
struct Map;

// The map or its component registry can be released first.
void DetachEventVolcanoes(Map&);
}
