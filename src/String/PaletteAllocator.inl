#pragma once

#include "String/PaletteAllocator.hpp"

#include <new>

namespace String {

// Linux XP2 RVA 0x27240d0
// Linux XP2 RVA 0x290da20
template<unsigned N, class Allocator>
PaletteAllocator<N, Allocator>::PaletteAllocator() : m_pBins(nullptr), m_pAllocs(nullptr) {}

// Linux XP2 RVA 0x27240e0
// Linux XP2 RVA 0x290da40
template<unsigned N, class Allocator>
PaletteAllocator<N, Allocator>::~PaletteAllocator() {
    Release();
}

// Linux XP2 RVA 0x2724130
// Linux XP2 RVA 0x290dbb0
template<unsigned N, class Allocator>
void PaletteAllocator<N, Allocator>::Release() {
    auto* allocation = m_pAllocs;
    while (allocation) {
        auto* next = allocation->pNext;
        m_BaseAllocator.LocalFree(allocation);
        allocation = next;
    }
    m_pBins = nullptr;
    m_pAllocs = nullptr;
}

// Linux XP2 RVA 0x2724270
template<unsigned N, class Allocator>
void* PaletteAllocator<N, Allocator>::Alloc(uint bytes, uint alignment) {
    const uint size = (bytes + alignment - 1) & -alignment;
    if (size >= BinSize - MinBinSize) {
        uint offset = 0;
        if (alignment > BaseAlignment) offset = alignment - BaseAlignment;
        auto* block = static_cast<byte*>(AllocBlock(size));
        return block ? block + offset : nullptr;
    }

    for (auto* bin = m_pBins; bin; bin = bin->pNext) {
        if (bin->GetAlignment() == alignment && bin->GetBytesRemaining() >= size)
            return bin->Alloc(size);
    }
    void* storage = AllocBlock(sizeof(Bin));
    if (!storage) return nullptr;
    auto* bin = new (storage) Bin(alignment);
    bin->pNext = m_pBins;
    m_pBins = bin;
    return bin->Alloc(size);
}

// Linux XP2 RVA 0x2724cd0
template<unsigned N, class Allocator>
void* PaletteAllocator<N, Allocator>::AllocBlock(uint bytes) {
    void* storage = m_BaseAllocator.LocalAlloc(size_t(bytes) + BaseAlignment, BaseAlignment);
    if (!storage) return nullptr;
    m_pAllocs = new (storage) Allocation{m_pAllocs};
    return m_pAllocs->GetAlloc();
}

// Linux XP2 RVA 0x2724d10
template<unsigned N, class Allocator>
uint PaletteAllocator<N, Allocator>::Bin::GetAlignment() const {
    return uiAlignment;
}

// Linux XP2 RVA 0x2724d20
template<unsigned N, class Allocator>
uint64 PaletteAllocator<N, Allocator>::Bin::GetBytesRemaining() const {
    return BinSize - uiCurrentOffset;
}

// Linux XP2 RVA 0x2724d30
template<unsigned N, class Allocator>
void* PaletteAllocator<N, Allocator>::Bin::Alloc(uint bytes) {
    const auto offset = uiCurrentOffset;
    uiCurrentOffset += bytes;
    return Mem + offset;
}

// Linux XP2 RVA 0x2724d40
template<unsigned N, class Allocator>
PaletteAllocator<N, Allocator>::Bin::Bin(uint alignment)
    : pNext(nullptr), uiAlignment(alignment), uiCurrentOffset(0) {
    if (alignment > BaseAlignment) uiCurrentOffset = alignment - BaseAlignment;
}

// Linux XP2 RVA 0x2724d90
template<unsigned N, class Allocator>
void* PaletteAllocator<N, Allocator>::Allocation::GetAlloc() {
    return reinterpret_cast<byte*>(this) + BaseAlignment;
}

} // namespace String
