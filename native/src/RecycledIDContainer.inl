#pragma once

#include "RecycledIDContainer.hpp"
#include "Platform/Memory.hpp"
#include <cstring>
#include <new>

// Linux XP2 template RecycledIDContainer.RecycledIDContainer
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::RecycledIDContainer()
    : m_uiCount(0), m_uiLastIndex(0), m_uiCurrentIDBits(0),
      m_uiHeadFreeEntry(InvalidID), m_uiTailFreeEntry(InvalidID),
      m_pHeadAllocatedEntry(nullptr), m_pTailAllocatedEntry(nullptr) {}

// Linux XP2 template RecycledIDContainer.~RecycledIDContainer
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::~RecycledIDContainer() { Destroy(); }

// Linux XP2 template RecycledIDContainer.Capacity
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::Capacity() const { return m_kBlocks.size() * N; }

// Linux XP2 RVA 0x1fcda40
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::Size() const { return m_uiCount; }

// Linux XP2 RVA 0x2a5d3c0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::FreeSize() const { return Capacity() - Size(); }

// Linux XP2 RVA 0x20bcfd0
template<class T, unsigned N, unsigned B>
int RecycledIDContainer<T, N, B>::GetLastIndex() const { return m_uiLastIndex; }

// Linux XP2 RVA 0x2a5cc90
// Linux XP2 RVA 0x2ae4290
// Linux XP2 RVA 0x2baa650
// Linux XP2 RVA 0x2d1f500
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::Find(GameCore::IDType id) const {
    if (id == InvalidID) return nullptr;
    const uint i = id & IndexBitsMask;
    return i / N < m_kBlocks.size() ? m_kBlocks[i / N]->m_aEntries[i % N].m_pObject : nullptr;
}

// Linux XP2 template RecycledIDContainer.GetAtIndex
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::GetAtIndex(int index) const {
    const uint i = index;
    return i / N < m_kBlocks.size() ? m_kBlocks[i / N]->m_aEntries[i % N].m_pObject : nullptr;
}

// Linux XP2 RVA 0x2d20160
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry& RecycledIDContainer<T, N, B>::GetBlockEntry(GameCore::IDType id) {
    const uint i = id & IndexBitsMask;
    return m_kBlocks[i / N]->m_aEntries[i % N];
}

// Linux XP2 RVA 0x2a5d3e0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::BeginFreeEntryIndex() const { return m_uiHeadFreeEntry; }

// Linux XP2 RVA 0x2a5d3f0
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::NextFreeEntryIndex(uint i) const {
    return i == InvalidID ? i : m_kBlocks[i / N]->m_aEntries[i % N].m_uiPrev;
}

// Linux XP2 RVA 0x2a5d350
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::BeginIndex(int* i) const {
    *i = 0;
    return NextIndex(i);
}

// Linux XP2 RVA 0x2a5d360
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::NextIndex(int* i) const {
    while (*i <= GetLastIndex()) {
        auto* object = GetAtIndex(*i);
        ++*i;
        if (object) return object;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d1f800
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::BeginIndex(int* i) {
    *i = 0;
    return NextIndex(i);
}

// Linux XP2 RVA 0x2d1f8f0
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::NextIndex(int* i) {
    while (*i <= GetLastIndex()) {
        auto* object = GetAtIndex(*i);
        ++*i;
        if (object) return object;
    }
    return nullptr;
}

// Linux XP2 template RecycledIDContainer.Reserve
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Reserve(uint count) {
    if (Capacity() >= count) return;
    const uint missing = count - Capacity();
    const uint blocks = missing / N + (missing % N != 0);
    for (uint i = 0; i < blocks; ++i) AddBlock();
}

// Linux XP2 template RecycledIDContainer.AddBlock
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::AddBlock() {
    const uint first = m_kBlocks.size() * N;
    if (first > IndexBitsMask) return;
    // The payload array directly follows the header in the same allocation.
    void* data = Platform::Malloc(sizeof(BlockHeader) + sizeof(T) * N,
        "../../../Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h", 740, 1, 0);
    if (!data) return;
    auto* block = ::new (data) BlockHeader;
    m_kBlocks.push_back(block);
    if (m_uiTailFreeEntry != InvalidID) GetBlockEntry(m_uiTailFreeEntry).m_uiPrev = first;
    else if (m_uiHeadFreeEntry == InvalidID) m_uiHeadFreeEntry = first;
    for (uint i = 0; i < N; ++i) {
        block->m_aEntries[i].m_pObject = nullptr;
        block->m_aEntries[i].m_uiPrev = first + i + 1;
    }
    block->m_aEntries[N - 1].m_uiPrev = InvalidID;
    m_uiTailFreeEntry = first + N - 1;
}

// Linux XP2 template RecycledIDContainer.AddAt
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::AddAt(GameCore::IDType id) {
    const uint index = id & IndexBitsMask;
    Reserve(index + 1);
    auto& entry = GetBlockEntry(index);
    if (entry.m_pObject) return entry.m_pObject;

    uint prev = InvalidID;
    uint* link = &m_uiHeadFreeEntry;
    while (*link != index) {
        prev = *link;
        link = &GetBlockEntry(prev).m_uiPrev;
    }
    *link = entry.m_uiPrev;
    if (m_uiTailFreeEntry == index) m_uiTailFreeEntry = prev;
    auto* storage = reinterpret_cast<unsigned char*>(m_kBlocks[index / N] + 1);
    entry.m_pObject = reinterpret_cast<T*>(storage + sizeof(T) * (index % N));

    // Keep live entries ordered by slot, independent of the free list.
    int cursor = index + 1;
    auto* next = m_pTailAllocatedEntry && NextIndex(&cursor) ? &GetBlockEntry(cursor - 1) : nullptr;
    auto* before = next ? next->m_kLink.m_pPrev : m_pTailAllocatedEntry;
    entry.m_kLink = {before, next};
    if (before) before->m_kLink.m_pNext = &entry;
    else m_pHeadAllocatedEntry = &entry;
    if (next) next->m_kLink.m_pPrev = &entry;
    else m_pTailAllocatedEntry = &entry;

    std::memset(static_cast<void*>(entry.m_pObject), 0, sizeof(T));
    ::new (entry.m_pObject) T;
    ++m_uiCount;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    return entry.m_pObject;
}

// Linux XP2 template RecycledIDContainer.Add
template<class T, unsigned N, unsigned B>
GameCore::IDType RecycledIDContainer<T, N, B>::Add(T** out) {
    if (m_uiHeadFreeEntry == InvalidID) AddBlock();
    if (m_uiHeadFreeEntry == InvalidID) return InvalidID;
    const uint index = m_uiHeadFreeEntry;
    auto& entry = GetBlockEntry(index);
    m_uiHeadFreeEntry = entry.m_uiPrev;
    if (m_uiHeadFreeEntry == InvalidID) m_uiTailFreeEntry = InvalidID;
    auto* storage = reinterpret_cast<unsigned char*>(m_kBlocks[index / N] + 1);
    entry.m_pObject = reinterpret_cast<T*>(storage + sizeof(T) * (index % N));

    // Keep live entries ordered by slot, independent of the free list.
    int cursor = index + 1;
    auto* next = m_pTailAllocatedEntry && NextIndex(&cursor) ? &GetBlockEntry(cursor - 1) : nullptr;
    auto* before = next ? next->m_kLink.m_pPrev : m_pTailAllocatedEntry;
    entry.m_kLink = {before, next};
    if (before) before->m_kLink.m_pNext = &entry;
    else m_pHeadAllocatedEntry = &entry;
    if (next) next->m_kLink.m_pPrev = &entry;
    else m_pTailAllocatedEntry = &entry;

    std::memset(static_cast<void*>(entry.m_pObject), 0, sizeof(T));
    ::new (entry.m_pObject) T;
    ++m_uiCount;
    if (out) *out = entry.m_pObject;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    m_uiCurrentIDBits += 1u << B;
    return m_uiCurrentIDBits | index;
}

// Linux XP2 template RecycledIDContainer.Remove
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::Remove(GameCore::IDType id) {
    const uint index = id & IndexBitsMask;
    if (index / N >= m_kBlocks.size()) return nullptr;
    auto& entry = GetBlockEntry(index);
    if (!entry.m_pObject) return nullptr;
    entry.m_pObject->~T();
    entry.m_pObject = nullptr;
    auto* next = entry.m_kLink.m_pNext;
    auto* prev = entry.m_kLink.m_pPrev;
    if (prev) prev->m_kLink.m_pNext = next;
    else m_pHeadAllocatedEntry = next;
    if (next) next->m_kLink.m_pPrev = prev;
    else m_pTailAllocatedEntry = prev;
    entry.m_uiPrev = m_uiHeadFreeEntry;
    m_uiHeadFreeEntry = index;
    if (m_uiTailFreeEntry == InvalidID) m_uiTailFreeEntry = index;
    --m_uiCount;
    return next;
}

// Linux XP2 template RecycledIDContainer.Clear
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Clear() {
    m_uiHeadFreeEntry = m_kBlocks.empty() ? uint(InvalidID) : 0;
    uint index = 0;
    for (auto* block : m_kBlocks) {
        for (auto& entry : block->m_aEntries) {
            if (entry.m_pObject) entry.m_pObject->~T();
            entry.m_pObject = nullptr;
            entry.m_uiPrev = ++index;
        }
    }
    m_uiTailFreeEntry = index - 1;
    if (index) m_kBlocks.back()->m_aEntries[N - 1].m_uiPrev = InvalidID;
    m_uiCount = m_uiLastIndex = m_uiCurrentIDBits = 0;
    m_pHeadAllocatedEntry = m_pTailAllocatedEntry = nullptr;
}

// Linux XP2 template RecycledIDContainer.Destroy
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Destroy() {
    Clear();
    for (auto* block : m_kBlocks) Platform::Free(block);
    m_kBlocks.clear();
    m_uiHeadFreeEntry = m_uiTailFreeEntry = InvalidID;
}

// Linux XP2 RVA 0x2bac900
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::GetIndex(const BlockEntry* entry) {
    uint first = 0;
    for (auto* block : m_kBlocks) {
        auto* start = block->m_aEntries;
        if (entry >= start && entry < start + N) return first + (entry - start);
        first += N;
    }
    return InvalidID;
}

// Linux XP2 RVA 0x2ba9780
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::Remove(iterator& it) {
    return iterator(it.data() ? Remove(GetIndex(it.data())) : nullptr);
}

// Linux XP2 RVA 0x2ba1810
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::iterator::iterator() : m_pkBlock(nullptr) {}

// Linux XP2 RVA 0x2d20570
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::iterator::iterator(BlockEntry* entry) : m_pkBlock(entry) {}

// Linux XP2 RVA 0x2d1f9d0
template<class T, unsigned N, unsigned B>
T& RecycledIDContainer<T, N, B>::iterator::operator*() { return *m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2b0d530
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::iterator::operator->() { return m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2ba1820
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator& RecycledIDContainer<T, N, B>::iterator::operator=(const iterator&) = default;

// Linux XP2 RVA 0x2d1f9c0
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::iterator::operator!=(const iterator& rhs) {
    return m_pkBlock != rhs.m_pkBlock;
}

template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::iterator::operator==(const iterator& rhs) {
    return m_pkBlock == rhs.m_pkBlock;
}

// Linux XP2 RVA 0x2ba1830
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::iterator::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

// Linux XP2 RVA 0x2d1f9e0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator& RecycledIDContainer<T, N, B>::iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

// Linux XP2 RVA 0x2c8f5a0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::iterator::data() const { return m_pkBlock; }

// Linux XP2 RVA 0x2d20550
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::Begin() {
    return iterator(m_pHeadAllocatedEntry);
}

// Linux XP2 RVA 0x2d20580
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::End() { return iterator(nullptr); }

// Linux XP2 RVA 0x2d1f9a0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::begin() { return Begin(); }

// Linux XP2 RVA 0x2d1f9b0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::end() { return End(); }

// Linux XP2 RVA 0x2bab1a0
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::const_iterator::const_iterator() : m_pkBlock(nullptr) {}

// Linux XP2 RVA 0x2d20030
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::const_iterator::const_iterator(const BlockEntry* entry) : m_pkBlock(entry) {}

// Linux XP2 RVA 0x2d1f430
template<class T, unsigned N, unsigned B>
const T& RecycledIDContainer<T, N, B>::const_iterator::operator*() const { return *m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2ced6a0
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::const_iterator::operator->() const { return m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x2bab1b0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator& RecycledIDContainer<T, N, B>::const_iterator::operator=(const const_iterator&) = default;

// Linux XP2 RVA 0x2d1f400
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::const_iterator::operator!=(const const_iterator& rhs) {
    return m_pkBlock != rhs.m_pkBlock;
}

// Linux XP2 RVA 0x21d5cb0
template<class T, unsigned N, unsigned B>
bool RecycledIDContainer<T, N, B>::const_iterator::operator==(const const_iterator& rhs) {
    return m_pkBlock == rhs.m_pkBlock;
}

// Linux XP2 RVA 0x2ae46f0
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::const_iterator::operator++(int) {
    auto old = *this;
    ++*this;
    return old;
}

// Linux XP2 RVA 0x2d1f440
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator& RecycledIDContainer<T, N, B>::const_iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

// Linux XP2 RVA 0x2c914b0
template<class T, unsigned N, unsigned B>
const typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::const_iterator::data() const { return m_pkBlock; }

// Linux XP2 RVA 0x2d09510
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::Begin() const {
    return const_iterator(m_pHeadAllocatedEntry);
}

// Linux XP2 RVA 0x2d09540
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::End() const { return const_iterator(nullptr); }

// Linux XP2 RVA 0x2d0a2d0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::begin() const { return Begin(); }

// Linux XP2 RVA 0x2d0a2e0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::end() const { return End(); }
