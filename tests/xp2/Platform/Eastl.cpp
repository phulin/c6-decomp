#include <cstdint>
#include <cstring>
#include <EASTL/hash_map.h>
#include <EASTL/map.h>
#include <EASTL/string.h>
#include "CivTech/SDKSources/EASTL/EASTL/functional.h"
#include <cassert>

int main() {
    auto* alloc = eastl::GetDefaultAllocator();
    assert(alloc);
    auto* p = alloc->allocate(123, 64, 3);
    assert((reinterpret_cast<std::uintptr_t>(p) + 3) % 64 == 0);
    std::memset(p, 0x5a, 123);
    alloc->deallocate(p, 123);
    eastl::map<int, int> ordered;
    eastl::hash_map<int, int> hashed;
    for (int i = 0; i < 250; ++i) ordered[i] = hashed[i] = i * 3;
    for (int i = 0; i < 250; i += 2) ordered.erase(i);
    int next = 1;
    for (const auto& item : ordered) {
        assert(item.first == next && item.second == hashed[next]);
        next += 2;
    }
    assert(next == 251);
    eastl::string text;
    text.append_sprintf("%s %d", "hello", 42);
    assert(text == "hello 42");
}
