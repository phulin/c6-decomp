#pragma once

#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"

namespace Types {

// Linux XP2 RVA 0x2707150
template<class T, int Bytes, class Hook, int Align>
CustomBlockAllocator<T, Bytes, Hook, Align>::CustomBlockAllocator(Hook hook)
    : m_nElements(0), m_nCapacityInBlocks(0), m_pHead(nullptr),
      m_pEmptyListHead(nullptr), m_kMemHook(hook) {}

// Linux XP2 RVA 0x2707030
template<class T, int Bytes, class Hook, int Align>
CustomBlockAllocator<T, Bytes, Hook, Align>::~CustomBlockAllocator() {
    Clear();
}

// Linux XP2 RVA 0x27070a0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::Clear() {
    Node* block = m_pHead;
    while (block) {
        Node* next = block;
        block = block->pNextNode;
        --m_nCapacityInBlocks;
        m_kMemHook.LocalFree(next);
    }
    m_pHead = nullptr;
    m_pEmptyListHead = nullptr;
}

// Linux XP2 RVA 0x2707210
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::size() const {
    return m_nElements;
}

// Linux XP2 RVA 0x2707220
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::Capacity() const {
    return m_nCapacityInBlocks * ElementsPerBlock();
}

// Linux XP2 RVA 0x2707230
template<class T, int Bytes, class Hook, int Align>
uint CustomBlockAllocator<T, Bytes, Hook, Align>::ElementsPerBlock() {
    return (Bytes - sizeof(Node*)) / sizeof(T);
}

// Linux XP2 RVA 0x2707330
template<class T, int Bytes, class Hook, int Align>
T* CustomBlockAllocator<T, Bytes, Hook, Align>::AllocRaw() {
    if (!m_pEmptyListHead) AllocateNewBlock();
    T* slot = m_pEmptyListHead;
    m_pEmptyListHead = slot->ALLOC_GetNext();
    ++m_nElements;
    return slot;
}

// Linux XP2 RVA 0x27073a0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::AllocateNewBlock() {
    auto* block = static_cast<Node*>(m_kMemHook.LocalAlloc(Bytes, Align));
    ++m_nCapacityInBlocks;
    block->pNextNode = m_pHead;
    m_pHead = block;
    constexpr auto count = (Bytes - sizeof(Node*)) / sizeof(T);
    for (int i = int(count) - 1; i >= 0; --i) {
        T* slot = &m_pHead->at(i);
        slot->ALLOC_SetNext(m_pEmptyListHead);
        m_pEmptyListHead = slot;
    }
}

// Linux XP2 RVA 0x2707db0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::Free(T* slot) {
    slot->~T();
    FreeRaw(slot);
}

// Linux XP2 RVA 0x2707df0
template<class T, int Bytes, class Hook, int Align>
void CustomBlockAllocator<T, Bytes, Hook, Align>::FreeRaw(T* slot) {
    slot->ALLOC_SetNext(m_pEmptyListHead);
    m_pEmptyListHead = slot;
    --m_nElements;
}

} // namespace Types
