#pragma once

#include "Simulation/Movement/Types.hpp"

#include <cstdint>
#include <optional>

namespace Simulation::Movement {

enum class EventType : std::uint32_t {
    unit_restored = 0x6e8a2f93,
    unit_moves = 0xc50d66d6,
    unit_exhausted = 0xe992f3cd,
    formation_moves = 0x3d75b3ed,
    formation_zoc = 0xc52231ab,
};

struct Event {
    EventType type;
    Id id;
    std::optional<std::int32_t> value;

    bool operator==(const Event&) const = default;
};

// Events are synchronous. A receiver can change movement and formation membership
// links, but must retain the objects and member lists being traversed.
struct Reporter {
    virtual ~Reporter() = default;
    virtual void Send(Event event) = 0;
};

} // namespace Simulation::Movement
