#pragma once

#include "Serialization/MessageStream.hpp"

#include <cstdint>
#include <stdexcept>
#include <vector>

namespace Simulation::RecycledStream {

std::uint32_t word(std::istream& in);

// The allocator combines a low-word index with this generation on allocation.
std::uint32_t generation(std::istream& in);

// All five XP2 containers write the same tail. The native next-free index
// shares storage with the previous live pointer. Validate the partition
// before publishing the new chain, including the case with no free slots.
std::vector<std::uint16_t> links(std::istream& in, std::vector<bool>& used,
                                 std::size_t saved, std::size_t live);

} // namespace Simulation::RecycledStream
