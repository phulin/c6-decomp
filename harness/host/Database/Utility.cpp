#include "Database/Database.hpp"
#include "Platform/Memory.hpp"

namespace Platform {
int memcmp(const void* left, const void* right, std::size_t bytes);
}

namespace Database {

// Linux Civ6 VA 0x395dc90
unsigned int Hash(const char* text) {
    if (!text) return 0;
    const char* end = text;
    while (*end) ++end;
    unsigned int hash = 0x811c9dc5;
    std::size_t left = end - text;
    for (unsigned int value; left && (value = static_cast<unsigned char>(*text++)); --left)
        hash = hash * 0x1000193 ^ value;
    return hash;
}

// Linux Civ6 VA 0x395dcd4
bool operator==(const GUID& left, const GUID& right) { return Platform::memcmp(&left, &right, sizeof(GUID)) == 0; }

} // namespace Database
