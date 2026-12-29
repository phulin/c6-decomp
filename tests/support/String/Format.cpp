#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"

#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <vector>

// Test-only storage and formatting for the host's temporary SQL diagnostics.
namespace Platform {

template<>
void* StaticTempAllocator<5, 0>::StaticAlloc(size_t bytes, size_t) {
    return std::malloc(bytes);
}

template<>
void StaticTempAllocator<5, 0>::StaticFree(void* data) {
    std::free(data);
}

} // namespace Platform

namespace String {

template<>
TempT<ASCII>::TempT(const char* text) : BasicT<Platform::StaticTempAllocator<5, 0>, ASCII>(text) {}

template BasicT<Platform::StaticTempAllocator<5, 0>, ASCII>::~BasicT();

Temp Format(const char* format, ...) {
    va_list args;
    va_start(args, format);
    const int length = std::vsnprintf(nullptr, 0, format, args);
    va_end(args);
    if (length < 0) std::abort();
    std::vector<char> text(static_cast<size_t>(length) + 1);
    va_start(args, format);
    std::vsnprintf(text.data(), text.size(), format, args);
    va_end(args);
    return Temp(text.data());
}

} // namespace String
