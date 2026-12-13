#pragma once

#include <cstdint>

namespace c6::initialization {

// Recycled IDs keep the slot in the low half. Active entries are linked
// by slot even when a recently reused slot has a higher creation serial.
struct SlotOrder {
    bool operator()(std::uint32_t a, std::uint32_t b) const {
        if ((a & 0xffff) != (b & 0xffff)) return (a & 0xffff) < (b & 0xffff);
        return a < b;
    }
};

} // namespace c6::initialization
