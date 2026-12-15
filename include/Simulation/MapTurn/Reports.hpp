#pragma once

#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <functional>
#include <optional>

namespace Simulation::MapTurn {

using Id = std::int32_t;

struct Report {
    enum class Type : std::uint32_t { eruption = 0x280f6a6f, flood = 0x1c8fa8d7 };
    Type type;
    PlotCoord location;
    bool active;
    Id revealed_state;
    std::optional<bool> prevented{}; // Only present for the start of a flood.
    bool operator==(const Report&) const = default;
};

struct Reports {
    // A subscriber requires the local observer's visibility lookup.
    std::function<Id(Id player, Id plot)> revealed_state{};
    std::function<void(const Report&)> send{};
};

} // namespace Simulation::MapTurn
