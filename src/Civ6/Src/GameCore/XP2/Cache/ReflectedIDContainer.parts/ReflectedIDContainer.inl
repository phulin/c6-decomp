#pragma once

#include <new>

#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

// Linux XP2 RVA 0x27c9690
// Linux XP2 RVA 0x27d1600
// Linux XP2 RVA 0x27f3b10
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::ReflectedIDContainer()
    : m_uiCount(0), m_uiLastIndex(0), m_pHeadAllocatedEntry(nullptr), m_pTailAllocatedEntry(nullptr) {}

// Linux XP2 RVA 0x27c96b0
// Linux XP2 RVA 0x27d1620
// Linux XP2 RVA 0x27f3b30
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::~ReflectedIDContainer() {
    Destroy();
}

// Linux XP2 RVA 0x27c97b0
// Linux XP2 RVA 0x27d1720
// Linux XP2 RVA 0x27f3c30
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Clear() {
    if (m_kBlocks.size()) {
        for (auto block = m_kBlocks.begin(); block != m_kBlocks.end(); ++block) {
            for (unsigned i = 0; i < InstancesPerBlock; ++i) {
                BlockEntry& entry = (*block)->m_aEntries[i];
                if (entry.m_pObject) {
                    entry.m_pObject->~T();
                    entry.m_pObject = nullptr;
                }
            }
        }
    }
    m_uiCount = 0;
    m_uiLastIndex = 0;
    m_pHeadAllocatedEntry = nullptr;
    m_pTailAllocatedEntry = nullptr;
}

// Linux XP2 RVA 0x27c9a90
// Linux XP2 RVA 0x27d1920
// Linux XP2 RVA 0x27f4050
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Destroy() {
    Clear();
    for (auto block = m_kBlocks.begin(); block != m_kBlocks.end(); ++block) Platform::Free(*block);
    m_kBlocks.clear();
}

// Linux XP2 RVA 0x27c9920
// Linux XP2 RVA 0x27d17c0
// Linux XP2 RVA 0x27f3fb0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Find(GameCore::IDType id) const {
    if (id != static_cast<uint>(-1)) {
        const uint uiIndex = id & ((1u << IndexBitsTotal) - 1);
        const uint uiBlock = uiIndex / InstancesPerBlock;
        if (uiBlock < m_kBlocks.size()) {
            const uint uiOffset = uiIndex - uiBlock * InstancesPerBlock;
            return m_kBlocks[uiBlock]->m_aEntries[uiOffset].m_pObject;
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x27c7100
// Linux XP2 RVA 0x27f48a0
// Linux XP2 RVA 0x2c8f630
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::iterator(BlockEntry * pkBlock) : m_pkBlock(pkBlock) {}

// Linux XP2 RVA 0x27c6df0
// Linux XP2 RVA 0x27f3dd0
// Linux XP2 RVA 0x2c8f640
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator*() { return *m_pkBlock->m_pObject; }

// Linux XP2 RVA 0x27c6de0
// Linux XP2 RVA 0x27f3da0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
bool ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator!=(const iterator & rhs) { return m_pkBlock != rhs.m_pkBlock; }

// Linux XP2 RVA 0x27c6e00
// Linux XP2 RVA 0x27f3e70
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

// Linux XP2 RVA 0x27c70e0
// Linux XP2 RVA 0x27f3d80
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Begin() { return iterator(m_pHeadAllocatedEntry); }

// Linux XP2 RVA 0x27c7110
// Linux XP2 RVA 0x27f3db0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::End() { return iterator(nullptr); }

// Linux XP2 RVA 0x279f310
// Linux XP2 RVA 0x27a3940
// Linux XP2 RVA 0x27a9f40
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::GetAtIndex(uint uiIndex) const {
    const uint uiBlock = uiIndex / InstancesPerBlock;
    if (uiBlock < m_kBlocks.size()) {
        const uint uiSlot = uiIndex % InstancesPerBlock;
        return m_kBlocks[uiBlock]->m_aEntries[uiSlot].m_pObject;
    }
    return nullptr;
}

// Linux XP2 RVA 0x279f300
// Linux XP2 RVA 0x27a3930
// Linux XP2 RVA 0x27a9f30
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
int ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::GetLastIndex() const { return m_uiLastIndex; }

// Linux XP2 RVA 0x27c9bf0
// Linux XP2 RVA 0x27d1a80
// Linux XP2 RVA 0x27f41b0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
uint ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Capacity() const {
    return m_kBlocks.size() * InstancesPerBlock;
}

// Linux XP2 RVA 0x27c9c00
// Linux XP2 RVA 0x27d1a90
// Linux XP2 RVA 0x27f41c0
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::AddBlock() {
    if (m_kBlocks.size() * InstancesPerBlock <= IndexBitsMask) {
        auto* pkBlock = static_cast<BlockHeader*>(
            Platform::Malloc(sizeof(BlockHeader) + InstancesPerBlock * sizeof(T), "../../../Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h", 0x12d, 1, 0));
        if (pkBlock) {
            m_kBlocks.push_back(pkBlock);
            for (unsigned i = 0; i < InstancesPerBlock; ++i) {
                BlockEntry& entry = pkBlock->m_aEntries[i];
                entry.m_pObject = nullptr;
                entry.m_kLink.m_pPrev = nullptr;
                entry.m_kLink.m_pNext = nullptr;
            }
        }
    }
}

// Linux XP2 RVA 0x27c9b80
// Linux XP2 RVA 0x27d1a10
// Linux XP2 RVA 0x27f4140
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Reserve(uint uiCount) {
    if (uiCount > Capacity()) {
        const uint uiNeeded = uiCount - Capacity();
        uint uiBlocks = uiNeeded / InstancesPerBlock;
        if (uiBlocks * InstancesPerBlock < uiNeeded) ++uiBlocks;
        while (uiBlocks) {
            AddBlock();
            --uiBlocks;
        }
    }
}

// Linux XP2 RVA 0x27c96e0
// Linux XP2 RVA 0x27d1650
// Linux XP2 RVA 0x27f3b60
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::AddAt(GameCore::IDType id) {
    const uint uiIndex = id & ((1u << IndexBitsTotal) - 1);
    Reserve(uiIndex + 1);
    const uint uiBlock = uiIndex / InstancesPerBlock;
    const int uiSlot = uiIndex - uiBlock * InstancesPerBlock;
    T* pkStorage = reinterpret_cast<T*>(m_kBlocks[uiBlock] + 1) + uiSlot;
    BlockEntry& entry = m_kBlocks[uiBlock]->m_aEntries[uiSlot];
    T* pkObject = entry.m_pObject;
    if (!pkObject) {
        pkObject = pkStorage;
        entry.m_pObject = pkObject;
        new (static_cast<void*>(pkObject)) T;
        ++m_uiCount;
        if (!m_pHeadAllocatedEntry) {
            m_pHeadAllocatedEntry = &entry;
            m_pTailAllocatedEntry = &entry;
            entry.m_kLink.m_pNext = nullptr;
            entry.m_kLink.m_pPrev = nullptr;
        } else {
            m_pTailAllocatedEntry->m_kLink.m_pNext = &entry;
            entry.m_kLink.m_pNext = nullptr;
            entry.m_kLink.m_pPrev = m_pTailAllocatedEntry;
            m_pTailAllocatedEntry = &entry;
        }
        if (uiIndex > m_uiLastIndex) m_uiLastIndex = uiIndex;
    }
    return pkObject;
}

// Linux XP2 RVA 0x27c9850
// Linux XP2 RVA 0x27d1820
// Linux XP2 RVA 0x27f3e80
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
void ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Remove(GameCore::IDType id) {
    const uint uiIndex = id & ((1u << IndexBitsTotal) - 1);
    const uint uiBlock = uiIndex / InstancesPerBlock;
    if (uiBlock < m_kBlocks.size()) {
        const uint uiSlot = uiIndex - uiBlock * InstancesPerBlock;
        BlockEntry& entry = m_kBlocks[uiBlock]->m_aEntries[uiSlot];
        if (entry.m_pObject) {
            entry.m_pObject->~T();
            entry.m_pObject = nullptr;
            if (m_pHeadAllocatedEntry == &entry) {
                if (m_pTailAllocatedEntry == &entry) {
                    m_pHeadAllocatedEntry = nullptr;
                    m_pTailAllocatedEntry = nullptr;
                } else {
                    m_pHeadAllocatedEntry = entry.m_kLink.m_pNext;
                    m_pHeadAllocatedEntry->m_kLink.m_pPrev = nullptr;
                }
            } else if (m_pTailAllocatedEntry == &entry) {
                m_pTailAllocatedEntry = entry.m_kLink.m_pPrev;
                m_pTailAllocatedEntry->m_kLink.m_pNext = nullptr;
            } else {
                entry.m_kLink.m_pPrev->m_kLink.m_pNext = entry.m_kLink.m_pNext;
                entry.m_kLink.m_pNext->m_kLink.m_pPrev = entry.m_kLink.m_pPrev;
            }
            --m_uiCount;
        }
    }
}

// Iterator methods the library only has inlined
template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::iterator() : m_pkBlock(nullptr) {}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator->() { return m_pkBlock->m_pObject; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
bool ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator==(const iterator & rhs) { return m_pkBlock == rhs.m_pkBlock; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator=(const iterator & rhs) {
    m_pkBlock = rhs.m_pkBlock;
    return *this;
}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
const typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::operator++(int) {
    const iterator old(m_pkBlock);
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return old;
}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::BlockEntry * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::iterator::data() const { return m_pkBlock; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::const_iterator() : m_pkBlock(nullptr) {}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::const_iterator(const BlockEntry * pkBlock) : m_pkBlock(pkBlock) {}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator*() { return *m_pkBlock->m_pObject; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
T * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator->() { return m_pkBlock->m_pObject; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator=(const const_iterator & rhs) {
    m_pkBlock = rhs.m_pkBlock;
    return *this;
}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
bool ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator!=(const const_iterator & rhs) { return m_pkBlock != rhs.m_pkBlock; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
bool ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator==(const const_iterator & rhs) { return m_pkBlock == rhs.m_pkBlock; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
const typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator++(int) {
    const const_iterator old(m_pkBlock);
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return old;
}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator & ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::operator++() {
    m_pkBlock = m_pkBlock->m_kLink.m_pNext;
    return *this;
}

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
const typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::BlockEntry * ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator::data() const { return m_pkBlock; }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::Begin() const { return const_iterator(m_pHeadAllocatedEntry); }

template<class T, unsigned InstancesPerBlock, unsigned IndexBitsTotal>
typename ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::const_iterator ReflectedIDContainer<T, InstancesPerBlock, IndexBitsTotal>::End() const { return const_iterator(nullptr); }
