#include <EASTL/string.h>
#include <EASTL/vector.h>

#include <cstdint>

void check_reflection_allocators();

int main() {
    check_reflection_allocators();
    if (!eastl::GetDefaultAllocator())
        return 1;

    eastl::vector<eastl::string> names;
    names.emplace_back(128, 'a');
    names.push_back(names.front());
    names.front().back() = 'b';
    if (names.back().size() != 128 || names.back().back() != 'a')
        return 1;

    struct alignas(64) Element { int value; };
    eastl::vector<Element> values(4);
    return reinterpret_cast<std::uintptr_t>(values.data()) % alignof(Element) != 0;
}
