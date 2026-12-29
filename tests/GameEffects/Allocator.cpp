#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.parts/PaletteAllocator.inl"

#include <cassert>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

namespace {
using GameEffects::Memory::Allocator;

void storage() {
    using A = Allocator<unsigned>;
    static_assert(!std::is_trivially_copy_constructible<A>::value);
    static_assert(!std::is_trivially_destructible<A>::value);
    A original;
    A copy(original);
    assert(&(copy = original) == &copy);
    A::rebind<std::string>::other strings(copy);
    assert(strings == original && !(copy != strings));
    auto* values = original.allocate(2, &copy);
    const unsigned first = 71;
    copy.construct(values, first);
    original.construct(values + 1, 29u);
    assert(values[0] == 71 && values[1] == 29);
    copy.destroy(values + 1);
    original.destroy(values);
    copy.deallocate(values, 2);
    original.deallocate(nullptr, 0);

    std::vector<std::string, Allocator<std::string>> names(strings);
    names.emplace_back(128, 'A');
    names.emplace_back("B");
    assert(names.front() == std::string(128, 'A') && names.back() == "B");
}

void ownership() {
    using Owner = std::shared_ptr<std::string>;
    Allocator<Owner> a;
    auto* p = a.allocate(3);
    auto object = std::allocate_shared<std::string>(a, "World");
    std::weak_ptr<std::string> weak = object;
    a.construct(p);
    a.construct(p + 1, std::as_const(object));
    a.construct(p + 2, std::move(p[1]));
    assert(!p[0] && !p[1] && p[2] == object);
    object.reset();
    assert(!weak.expired() && *p[2] == "World");
    a.destroy(p + 2);
    assert(weak.expired());
    a.destroy(p + 1);
    a.destroy(p);
    a.deallocate(p, 3);
}

void palette() {
    String::PaletteAllocator<1024, Platform::StaticHeapAllocator<5, 0>> names;
    auto* first = static_cast<byte*>(names.Alloc(7, 4));
    auto* other = static_cast<byte*>(names.Alloc(12, 8));
    auto* second = static_cast<byte*>(names.Alloc(8, 4));
    assert(first && other && second == first + 8);
    assert(reinterpret_cast<std::uintptr_t>(other) % 8 == 0);
    first[6] = 11;
    other[11] = 12;
    second[7] = 13;
    auto* large = static_cast<byte*>(names.Alloc(1024, 16));
    assert(large);
    large[1023] = 14;
    assert(first[6] == 11 && other[11] == 12 && second[7] == 13);
    names.Release();
    names.Release();
    assert(names.Alloc(64, 1));
}

void aligned() {
    Platform::HeapAllocator<0, 0> heap;
    auto copy = heap;
    Platform::Allocator& base = copy;
    auto* bytes = static_cast<unsigned char*>(base.LocalAlloc(129, 64));
    assert(bytes && reinterpret_cast<std::uintptr_t>(bytes) % 64 == 0);
    bytes[128] = 51;
    base.LocalFree(bytes);
    Platform::HeapAllocator<19, 0> game;
    game.Free(game.Allocate(5, 1));

    Platform::StaticHeapAllocator<5, 0> strings;
    auto* ptr = strings.LocalAlloc(64, 32);
    assert(ptr && reinterpret_cast<std::uintptr_t>(ptr) % 32 == 0);
    strings.LocalFree(ptr);
    using Tagged = Platform::StaticHeapAllocator<1, 51>;
    ptr = Tagged::StaticAlloc(64, 16);
    assert(ptr && reinterpret_cast<std::uintptr_t>(ptr) % 16 == 0);
    Tagged::StaticFree(ptr);
}
} // namespace

int main() {
    storage();
    ownership();
    aligned();
    palette();
}
