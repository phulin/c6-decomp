#pragma once

#include "Serialization/MessageStream.hpp"

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace Simulation::RecycledStream {

inline std::uint32_t word(std::istream& in) {
    std::uint32_t value;
    MessageStream::Read(in, value);
    return value;
}

// The allocator combines a low-word index with this generation on allocation.
inline std::uint32_t generation(std::istream& in) {
    const auto value = word(in);
    if (value & 0xffff) throw std::invalid_argument("invalid component generation");
    return value;
}

// All five XP2 containers write the same tail. The native next-free index
// shares storage with the previous live pointer. Validate the partition
// before publishing the new chain, including the case with no free slots.
inline std::vector<std::uint16_t> links(std::istream& in, std::vector<bool>& used,
                                        std::size_t saved, std::size_t live) {
    const auto count = word(in);
    const auto head = word(in);
    const auto tail = word(in);
    if (live != saved || count != used.size() - saved ||
        (!count && (head != UINT32_MAX || tail != UINT32_MAX)))
        throw std::invalid_argument("invalid component free list");
    std::vector<std::uint16_t> order;
    order.reserve(count);
    for (std::uint32_t i = 0; i != count; ++i) {
        const auto slot = word(in);
        if (slot >= used.size() || used[slot] || (!i && slot != head) ||
            (i + 1 == count && slot != tail))
            throw std::invalid_argument("invalid component free link");
        used[slot] = true;
        order.push_back(static_cast<std::uint16_t>(slot));
    }
    return order;
}

} // namespace Simulation::RecycledStream
