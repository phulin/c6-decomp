#pragma once

#include <cstdint>

namespace Simulation::Initialization {

// Recycled IDs keep the slot in the low half. Active entries are linked
// by slot even when a recently reused slot has a higher creation serial.
struct SlotOrder {
    bool operator()(std::uint32_t a, std::uint32_t b) const;
};

} // namespace Simulation::Initialization
