#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/AllocationSites.hpp"

#include <new>
#include <utility>

namespace GameEffects::Memory {

// Keep the nontrivial by-value calling convention of the Linux specializations.
// Linux XP2 template Allocator.default
template<class T>
Allocator<T>::Allocator() = default;

// Linux XP2 template Allocator.copy
template<class T>
Allocator<T>::Allocator(const Allocator&) = default;

template<class T>
Allocator<T>& Allocator<T>::operator=(const Allocator&) = default;

// Linux XP2 template Allocator.destructor
template<class T>
Allocator<T>::~Allocator() = default;

// Linux XP2 template Allocator.convert
template<class T>
template<class U>
Allocator<T>::Allocator(const Allocator<U>&) {}

// Linux XP2 template Allocator.allocate
template<class T>
typename Allocator<T>::pointer Allocator<T>::allocate(size_type n, const void*) {
    C6_ASSERT(alignof(T) <= alignof(std::max_align_t));
    return static_cast<pointer>(Platform::Malloc(n * sizeof(T),
        Platform::AllocationSites::GameEffectsMemory,
        57, 51, 0x7ad33f55));
}

// Linux XP2 template Allocator.deallocate
template<class T>
void Allocator<T>::deallocate(pointer ptr, size_type) {
    Platform::Free(ptr);
}

// Linux XP2 template Allocator.construct
template<class T>
template<class U, class... Args>
void Allocator<T>::construct(U* ptr, Args&&... args) {
    ::new (static_cast<void*>(ptr)) U(std::forward<Args>(args)...);
}

// Linux XP2 template Allocator.destroy
template<class T>
template<class U>
void Allocator<T>::destroy(U* ptr) {
    ptr->~U();
}

template<class T, class U>
bool operator==(const Allocator<T>&, const Allocator<U>&) noexcept { return true; }

template<class T, class U>
bool operator!=(const Allocator<T>& lhs, const Allocator<U>& rhs) noexcept {
    return !(lhs == rhs);
}

} // namespace GameEffects::Memory
