#pragma once

#include <cstdint>
#include <string>

namespace Simulation::Movement {

struct UnitDefinition {
    std::string type{};
    std::uint32_t domain_hash = 0, formation_class_hash = 0;
    bool trader = false, spy = false, team_visibility = false;
    std::int32_t combat = 0, range = 0;
};

} // namespace Simulation::Movement
