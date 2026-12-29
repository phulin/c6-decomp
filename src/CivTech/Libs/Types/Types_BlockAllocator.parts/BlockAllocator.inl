#pragma once

#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/CustomBlockAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"

#include <new>

namespace Types {

// Linux XP2 RVA 0x2a4f310
// Linux XP2 RVA 0x2bfe4b0
template<class T>
T* DefaultBlockAllocatorElement<T>::GetVal() {
    return reinterpret_cast<T*>(aPayload);
}

// Linux XP2 RVA 0x2a4f390
// Linux XP2 RVA 0x2bfe530
template<class T>
DefaultBlockAllocatorElement<T>* DefaultBlockAllocatorElement<T>::ALLOC_GetNext() const {
    return m_pNextElement;
}

// Linux XP2 RVA 0x2a4f2c0
// Linux XP2 RVA 0x2bfe550
template<class T>
void DefaultBlockAllocatorElement<T>::ALLOC_SetNext(DefaultBlockAllocatorElement* next) {
    m_pNextElement = next;
}

// Linux XP2 RVA 0x2a4ef00
// Linux XP2 RVA 0x2bfd430
template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::BlockAllocator(mem_hook kMemHook)
    : CustomBlockAllocator<DefaultBlockAllocatorElement<T>, BLOCK_BYTES, mem_hook, T_ALIGN>(kMemHook) {}

template<class T, int BLOCK_BYTES, class mem_hook, int T_ALIGN>
BlockAllocator<T, BLOCK_BYTES, mem_hook, T_ALIGN>::~BlockAllocator() = default;

// Linux XP2 RVA 0x2a4ecc0
// Linux XP2 RVA 0x2bfcc20
template<class T, int Bytes, class Hook, int Align>
T* BlockAllocator<T, Bytes, Hook, Align>::Alloc() {
    auto* slot = CustomBlockAllocator<element_type, Bytes, Hook, Align>::AllocRaw();
    return ::new (slot->GetVal()) T;
}

// Linux XP2 RVA 0x2a4ec90
// Linux XP2 RVA 0x2bfdb60
template<class T, int Bytes, class Hook, int Align>
void BlockAllocator<T, Bytes, Hook, Align>::Free(T* value) {
    value->~T();
    CustomBlockAllocator<element_type, Bytes, Hook, Align>::FreeRaw(
        reinterpret_cast<element_type*>(value));
}

// Linux XP2 RVA 0x2bfde60
template<class T, int Bytes, class Hook, int Align>
unsigned BlockAllocator<T, Bytes, Hook, Align>::size() const {
    return CustomBlockAllocator<element_type, Bytes, Hook, Align>::size();
}

} // namespace Types
