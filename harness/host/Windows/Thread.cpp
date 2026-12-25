#include "Windows/Thread.hpp"

#include <cstdint>

// Aspyr's port leaves both of these to the operating system.
extern "C" {

// Linux Civ6 VA 0x2ce1194
std::uint32_t SetThreadIdealProcessor(void*, std::uint32_t) { return -1; }

// Linux Civ6 VA 0x2ce10d6
int SetThreadPriority(void*, int) { return 1; }

} // extern "C"
