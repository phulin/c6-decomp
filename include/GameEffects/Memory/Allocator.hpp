#pragma once

#include "Platform/Allocator.hpp"

#include <cstddef>
#include <memory>
#include <utility>

namespace GameEffects::Memory {

template<class T>
class Allocator {
public:
    using value_type = T;
    using size_type = std::size_t;
    using pointer = T*;
    using const_pointer = const T*;

    Allocator() noexcept;
    Allocator(const Allocator&) noexcept;
    ~Allocator();

    // Linux XP2 template Allocator.convert
    template<class U>
    Allocator(const Allocator<U>&) noexcept {}

    // Linux XP2 template Allocator.allocate
    [[nodiscard]] pointer allocate(size_type n, const void* = nullptr) {
        static_assert(alignof(T) <= alignof(std::max_align_t));
        return static_cast<pointer>(Platform::Malloc(n * sizeof(T),
            "../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h",
            57, 51, 0x7ad33f55));
    }

    // Linux XP2 template Allocator.deallocate
    void deallocate(pointer ptr, size_type) noexcept {
        Platform::Free(ptr);
    }

    // Linux XP2 template Allocator.construct
    template<class U, class... Args>
    void construct(U* ptr, Args&&... args) {
        std::construct_at(ptr, std::forward<Args>(args)...);
    }

    // Linux XP2 template Allocator.destroy
    template<class U>
    void destroy(U* ptr) {
        std::destroy_at(ptr);
    }
};

template<class T, class U>
bool operator==(const Allocator<T>&, const Allocator<U>&) noexcept { return true; }

template<class T, class U>
bool operator!=(const Allocator<T>& lhs, const Allocator<U>& rhs) noexcept {
    return !(lhs == rhs);
}

// Keep the nontrivial by-value calling convention of the Linux specializations.
// Linux XP2 template Allocator.default
template<class T> Allocator<T>::Allocator() noexcept = default;

// Linux XP2 template Allocator.copy
template<class T> Allocator<T>::Allocator(const Allocator&) noexcept = default;

// Linux XP2 template Allocator.destructor
template<class T> Allocator<T>::~Allocator() = default;

} // namespace GameEffects::Memory
