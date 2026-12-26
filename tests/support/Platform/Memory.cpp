#include <cstddef>
#include <cstring>

// The host's memory copy for native tests.
namespace Platform {

void* memcpy(void* destination, const void* source, std::size_t bytes) {
    return std::memcpy(destination, source, bytes);
}

} // namespace Platform
