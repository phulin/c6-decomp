#pragma once

#include <cstddef>

// Civ6 imports used for the configuration maps, including the matching
// placement delete on constructor failure (XP2 0x28e53f8 and 0x28ea3b0).
namespace Platform {
int GetMemBlockType();
}

void* operator new(std::size_t, int, const char*, int, int, int);
void operator delete(void*, int, const char*, int, int, int) noexcept;
