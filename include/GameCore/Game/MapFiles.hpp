#pragma once

#include "Simulation/Initialization/Types.hpp"
#include "XP2/Types.hpp"

#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace Simulation::Initialization {

// Engine path and serialization services. The caller owns any open database.
// The close_world_builder_map step closes it even on failed initialization.
struct MapFiles {
    std::function<std::optional<std::string>(std::string_view)> resolve;
    std::function<GameCore::WorldBuilder::IDatabasePtr()> database;
    std::function<bool(std::string_view)> open;
    std::function<void(std::string_view path, Hash cause, Hash key)> report_open_error;
    std::function<void(std::string_view)> load_state;
};

} // namespace Simulation::Initialization
