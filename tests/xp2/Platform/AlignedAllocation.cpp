#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include <cstdint>
#include <cstring>

int main() {
    const std::size_t alignments[] = {1, 4, 8, 16, 32, 64, 4096};
    for (auto alignment : alignments) {
        const std::size_t size = alignment + 3;
        void* data = Platform::MallocAligned(size, alignment, __FILE__, __LINE__, 0, 0);
        if (!data) return 1;
        const bool aligned = reinterpret_cast<std::uintptr_t>(data) % alignment == 0;
        std::memset(data, 0x5a, size);
        Platform::FreeAligned(data);
        if (!aligned) return 2;
    }
    Platform::FreeAligned(nullptr);
}
