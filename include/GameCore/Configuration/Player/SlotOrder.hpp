#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace Simulation::Initialization {

// Recycled IDs keep the slot in the low half. Active entries are linked
// by slot even when a recently reused slot has a higher creation serial.
struct SlotOrder {
    bool operator()(std::uint32_t a, std::uint32_t b) const {
        if ((a & 0xffff) != (b & 0xffff)) return (a & 0xffff) < (b & 0xffff);
        return a < b;
    }
};

// Local representation of the unit and formation free lists. Fresh slots
// follow the last occupied slot once all released entries have been reused.
struct ComponentSlots {
    std::uint32_t serial = 0;
    std::vector<std::uint16_t> released{};
    std::uint32_t Allocate(std::size_t count);
    void Extend(std::size_t count, std::uint32_t capacity);
    void ReserveSlot(std::size_t count, std::uint32_t id);
};

} // namespace Simulation::Initialization
