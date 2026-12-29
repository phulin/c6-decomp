#pragma once

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDFreeList.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/AllocationSites.hpp"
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
    const uint block = i / N;
    if (block >= m_kBlocks.size()) return nullptr;
    const uint offset = i - block * N;
    return m_kBlocks[block]->m_aEntries[offset].m_pObject;
}

// Linux XP2 template RecycledIDContainer.GetAtIndex
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::GetAtIndex(int index) const {
    const uint i = index;
    const uint block = i / N;
    if (block >= m_kBlocks.size()) return nullptr;
    const int offset = i - block * N;
    return m_kBlocks[block]->m_aEntries[offset].m_pObject;
}

// Linux XP2 RVA 0x2d20160
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry& RecycledIDContainer<T, N, B>::GetBlockEntry(GameCore::IDType id) {
    const uint i = id & IndexBitsMask;
    const uint block = i / N;
    const uint offset = i - block * N;
    return m_kBlocks[block]->m_aEntries[offset];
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
    for (; *i < GetLastIndex() + 1; ++*i) {
        auto* object = GetAtIndex(*i);
        if (object) {
            ++*i;
            return object;
        }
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
    for (; *i < GetLastIndex() + 1; ++*i) {
        auto* object = GetAtIndex(*i);
        if (object) {
            ++*i;
            return object;
        }
    }
    return nullptr;
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::EndIndex(int* index) {
    *index = GetLastIndex();
    return PrevIndex(index);
}

template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::PrevIndex(int* index) {
    return const_cast<T*>(static_cast<const RecycledIDContainer&>(*this).PrevIndex(index));
}

// Linux XP2 RVA 0x2cedac0
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::EndIndex(int* i) const {
    *i = GetLastIndex();
    return PrevIndex(i);
}

// Linux XP2 RVA 0x2cedb90
template<class T, unsigned N, unsigned B>
const T* RecycledIDContainer<T, N, B>::PrevIndex(int* i) const {
    while (*i >= 0) {
        auto* object = GetAtIndex(*i);
        --*i;
        if (object) return object;
    }
    return nullptr;
}

// Linux XP2 template RecycledIDContainer.Reserve
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Reserve(uint count) {
    if (count <= Capacity()) return;
    const uint missing = count - Capacity();
    uint blocks = missing / N;
    if (blocks * N < missing) ++blocks;
    while (blocks--) AddBlock();
}

// Linux XP2 template RecycledIDContainer.AddBlock
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::AddBlock() {
    const uint first = m_kBlocks.size() * N;
    if (first >= IndexBitsMask + 1) return;
    // The payload array directly follows the header in the same allocation.
    void* data = Platform::Malloc(sizeof(BlockHeader) + sizeof(T) * N,
        Platform::AllocationSites::RecycledIDContainer, 740, 1, 0);
    auto* block = static_cast<BlockHeader*>(data);
    if (!block) return;
    ::new (block) BlockHeader;
    m_kBlocks.push_back(block);
    if (m_uiTailFreeEntry != InvalidID) {
        const uint tail = m_uiTailFreeEntry;
        const uint tailBlock = tail / N;
        const uint offset = tail - tailBlock * N;
        m_kBlocks[tailBlock]->m_aEntries[offset].m_uiPrev = first;
    } else if (m_uiHeadFreeEntry == InvalidID) {
        m_uiHeadFreeEntry = first;
    }
    for (uint i = 0; i < N - 1; ++i) {
        auto& entry = block->m_aEntries[i];
        entry.m_pObject = nullptr;
        entry.m_uiPrev = first + i + 1;
    }
    auto& last = block->m_aEntries[N - 1];
    last.m_pObject = nullptr;
    last.m_uiPrev = InvalidID;
    m_uiTailFreeEntry = first + N - 1;
}

template<class T, unsigned N, unsigned B>
__forceinline void RecycledIDContainer<T, N, B>::LinkEntry(BlockEntry* entry, uint index) {
    if (m_pTailAllocatedEntry) {
        for (int i = index + 1; i < GetLastIndex() + 1; ++i) {
            if (GetAtIndex(i)) {
                auto& next = GetBlockEntry(i);
                entry->m_kLink.m_pPrev = next.m_kLink.m_pPrev;
                next.m_kLink.m_pPrev = entry;
                entry->m_kLink.m_pNext = &next;
                if (!entry->m_kLink.m_pPrev) m_pHeadAllocatedEntry = entry;
                else entry->m_kLink.m_pPrev->m_kLink.m_pNext = entry;
                return;
            }
        }
        m_pTailAllocatedEntry->m_kLink.m_pNext = entry;
        entry->m_kLink.m_pPrev = m_pTailAllocatedEntry;
        entry->m_kLink.m_pNext = nullptr;
        m_pTailAllocatedEntry = entry;
    } else {
        m_pHeadAllocatedEntry = entry;
        m_pTailAllocatedEntry = entry;
        entry->m_kLink.m_pPrev = nullptr;
        entry->m_kLink.m_pNext = nullptr;
    }
}

// Linux XP2 template RecycledIDContainer.AddAt
template<class T, unsigned N, unsigned B>
T* RecycledIDContainer<T, N, B>::AddAt(GameCore::IDType id) {
    const uint requested = id & IndexBitsMask;
    Reserve(requested + 1);
    uint blockIndex = requested / N;
    uint offset = requested - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto* entry = &block->m_aEntries[offset];
    if (entry->m_pObject) return entry->m_pObject;

    uint prev = InvalidID;
    uint index = m_uiHeadFreeEntry;
    while (requested != index) {
        blockIndex = index / N;
        offset = index - blockIndex * N;
        block = m_kBlocks[blockIndex];
        entry = &block->m_aEntries[offset];
        prev = index;
        index = entry->m_uiPrev;
    }
    blockIndex = index / N;
    offset = index - blockIndex * N;
    block = m_kBlocks[blockIndex];
    entry = &block->m_aEntries[offset];
    if (index == m_uiHeadFreeEntry) {
        if (m_uiHeadFreeEntry == m_uiTailFreeEntry) m_uiHeadFreeEntry = m_uiTailFreeEntry = InvalidID;
        else m_uiHeadFreeEntry = entry->m_uiPrev;
    } else {
        const uint prevBlockIndex = prev / N;
        const uint prevOffset = prev - prevBlockIndex * N;
        auto* prevBlock = m_kBlocks[prevBlockIndex];
        prevBlock->m_aEntries[prevOffset].m_uiPrev = entry->m_uiPrev;
        if (index == m_uiTailFreeEntry) m_uiTailFreeEntry = prev;
    }
    auto* storage = reinterpret_cast<unsigned char*>(block + 1);
    T* object = reinterpret_cast<T*>(storage + sizeof(T) * offset);
    entry->m_pObject = object;

    LinkEntry(entry, index);

    ::new (object) T();
    ++m_uiCount;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    return object;
}

// Linux XP2 template RecycledIDContainer.Add
template<class T, unsigned N, unsigned B>
GameCore::IDType RecycledIDContainer<T, N, B>::Add(T** out) {
    if (m_uiHeadFreeEntry == InvalidID) AddBlock();
    const uint index = m_uiHeadFreeEntry;
    if (index != InvalidID) {
    const uint blockIndex = index / N;
    const uint offset = index - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto* storage = reinterpret_cast<unsigned char*>(block + 1);
    T* object = reinterpret_cast<T*>(storage + sizeof(T) * offset);
    auto& entry = block->m_aEntries[offset];
    entry.m_pObject = object;
    m_uiHeadFreeEntry = entry.m_uiPrev;
    if (m_uiHeadFreeEntry == InvalidID) m_uiTailFreeEntry = InvalidID;

    LinkEntry(&entry, index);

    ::new (object) T();
    ++m_uiCount;
    if (out) *out = object;
    if (index > m_uiLastIndex) m_uiLastIndex = index;
    m_uiCurrentIDBits += 1u << B;
    return m_uiCurrentIDBits | index;
    }
    return InvalidID;
}

// Linux XP2 template RecycledIDContainer.Remove
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::BlockEntry* RecycledIDContainer<T, N, B>::Remove(GameCore::IDType id) {
    BlockEntry* next = nullptr;
    const uint index = id & IndexBitsMask;
    const uint blockIndex = index / N;
    if (blockIndex < m_kBlocks.size()) {
    const uint offset = index - blockIndex * N;
    auto* block = m_kBlocks[blockIndex];
    auto& entry = block->m_aEntries[offset];
    if (entry.m_pObject) {
    entry.m_pObject->~T();
    entry.m_pObject = nullptr;

    if (&entry == m_pTailAllocatedEntry) {
        if (entry.m_kLink.m_pPrev) {
            entry.m_kLink.m_pPrev->m_kLink.m_pNext = nullptr;
            m_pTailAllocatedEntry = entry.m_kLink.m_pPrev;
        } else {
            m_pTailAllocatedEntry = nullptr;
            m_pHeadAllocatedEntry = nullptr;
        }
    } else if (&entry == m_pHeadAllocatedEntry) {
        next = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pNext->m_kLink.m_pPrev = nullptr;
        m_pHeadAllocatedEntry = entry.m_kLink.m_pNext;
    } else {
        next = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pPrev->m_kLink.m_pNext = entry.m_kLink.m_pNext;
        entry.m_kLink.m_pNext->m_kLink.m_pPrev = entry.m_kLink.m_pPrev;
    }
    entry.m_uiPrev = m_uiHeadFreeEntry;
    m_uiHeadFreeEntry = index;
    if (m_uiTailFreeEntry == InvalidID) m_uiTailFreeEntry = index;
    --m_uiCount;
    }
    }
    return next;
}

// Linux XP2 template RecycledIDContainer.Clear
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Clear() {
    if (m_kBlocks.size()) {
        m_uiHeadFreeEntry = 0;
        uint index = 0;
        for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); index += N, ++it) {
            for (uint i = 0; i < N; ++i) {
                auto& entry = (*it)->m_aEntries[i];
                if (entry.m_pObject) {
                    entry.m_pObject->~T();
                    entry.m_pObject = nullptr;
                }
                entry.m_uiPrev = index + i + 1;
            }
        }
        m_uiTailFreeEntry = index - 1;
        m_kBlocks.back()->m_aEntries[N - 1].m_uiPrev = InvalidID;
    } else {
        m_uiHeadFreeEntry = InvalidID;
        m_uiTailFreeEntry = InvalidID;
    }
    m_uiCount = 0;
    m_uiLastIndex = 0;
    m_uiCurrentIDBits = 0;
    m_pHeadAllocatedEntry = nullptr;
    m_pTailAllocatedEntry = nullptr;
}

// Linux XP2 template RecycledIDContainer.Destroy
template<class T, unsigned N, unsigned B>
void RecycledIDContainer<T, N, B>::Destroy() {
    Clear();
    for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); ++it) Platform::Free(*it);
    m_kBlocks.clear();
    m_uiHeadFreeEntry = m_uiTailFreeEntry = InvalidID;
}

// Linux XP2 RVA 0x2bac900
template<class T, unsigned N, unsigned B>
uint RecycledIDContainer<T, N, B>::GetIndex(const BlockEntry* entry) {
    if (m_kBlocks.size() > 0) {
        uint first = 0;
        for (auto it = m_kBlocks.begin(); it != m_kBlocks.end(); ++it) {
            const auto* start = (*it)->m_aEntries;
            if (entry >= start && entry < start + N) {
                const uint offset = reinterpret_cast<uintptr_t>(entry) - reinterpret_cast<uintptr_t>(start);
                return first + offset / sizeof(BlockEntry);
            }
            first += N;
        }
    }
    return InvalidID;
}

// Linux XP2 RVA 0x2ba9780
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::iterator RecycledIDContainer<T, N, B>::Remove(iterator& it) {
    if (it.data()) return iterator(Remove(GetIndex(it.data())));
    return iterator(nullptr);
}

// Linux XP2 RVA 0x2ba1810
template<class T, unsigned N, unsigned B>
RecycledIDContainer<T, N, B>::iterator::iterator() {}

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
RecycledIDContainer<T, N, B>::const_iterator::const_iterator() {}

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

// Linux XP2 RVA 0x294d2f0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::cbegin() const { return Begin(); }

// Linux XP2 RVA 0x2d0a2e0
template<class T, unsigned N, unsigned B>
typename RecycledIDContainer<T, N, B>::const_iterator RecycledIDContainer<T, N, B>::end() const { return End(); }
