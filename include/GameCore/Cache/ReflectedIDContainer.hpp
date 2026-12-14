#pragma once

#include <EASTL/vector.h>
#include <cstddef>
#include <memory>

// XP2 Cache/ReflectedIDContainer.h. Each block has eight entries followed
// by eight in-place objects. Only occupied slots have a live T.
template<class T, unsigned int InstancesPerBlock, unsigned int IndexBitsTotal>
class ReflectedIDContainer {
    static_assert(InstancesPerBlock == 8 && IndexBitsTotal == 16);
    static constexpr unsigned int indexMask = (1u << IndexBitsTotal) - 1;

    struct BlockEntry {
        T* m_pObject;
        struct Link {
            BlockEntry* m_pPrev;
            BlockEntry* m_pNext;
        };
        union {
            Link m_kLink;
            unsigned int m_uiPrev;
        };
    };
    struct BlockHeader {
        BlockEntry m_aEntries[InstancesPerBlock]{};
        alignas(T) std::byte storage[InstancesPerBlock][sizeof(T)];
    };
    using BlockArray = eastl::vector<BlockHeader*>;

public:
    class iterator {
    public:
        explicit iterator(BlockEntry* entry) : m_pkBlock(entry) {}
        bool operator!=(const iterator& other) { return m_pkBlock != other.m_pkBlock; }
        T* operator*() { return m_pkBlock->m_pObject; }
        iterator& operator++() {
            m_pkBlock = m_pkBlock->m_kLink.m_pNext;
            return *this;
        }
    protected:
        BlockEntry* m_pkBlock;
    };
    class const_iterator {
    public:
        explicit const_iterator(const BlockEntry* entry) : m_pkBlock(entry) {}
        bool operator!=(const const_iterator& other) { return m_pkBlock != other.m_pkBlock; }
        const T* operator*() { return m_pkBlock->m_pObject; }
        const_iterator& operator++() {
            m_pkBlock = m_pkBlock->m_kLink.m_pNext;
            return *this;
        }
        const BlockEntry* data() const { return m_pkBlock; }
    protected:
        const BlockEntry* m_pkBlock;
    };

    ReflectedIDContainer() = default;
    ReflectedIDContainer(const ReflectedIDContainer&) = delete;
    ReflectedIDContainer& operator=(const ReflectedIDContainer&) = delete;
    ~ReflectedIDContainer() { Destroy(); }

    iterator Begin() { return iterator(m_pHeadAllocatedEntry); }
    iterator End() { return iterator(nullptr); }
    const_iterator Begin() const { return const_iterator(m_pHeadAllocatedEntry); }
    const_iterator End() const { return const_iterator(nullptr); }
    unsigned int Size() const { return m_uiCount; }
    unsigned int GetLastIndex() const { return m_uiLastIndex; }
    unsigned int Capacity() const { return m_kBlocks.size() * InstancesPerBlock; }

    T* Find(unsigned int id) const {
        const auto index = id & indexMask;
        if (id == ~0u || index >= Capacity()) return nullptr;
        return m_kBlocks[index / InstancesPerBlock]->m_aEntries[index % InstancesPerBlock].m_pObject;
    }

    T* AddAt(unsigned int id) {
        const auto index = id & indexMask;
        Reserve(index + 1);
        auto* block = m_kBlocks[index / InstancesPerBlock];
        const auto slot = index % InstancesPerBlock;
        auto& entry = block->m_aEntries[slot];
        if (entry.m_pObject) return entry.m_pObject;

        entry.m_pObject = ::new (block->storage[slot]) T;
        ++m_uiCount;
        if (m_pHeadAllocatedEntry) m_pTailAllocatedEntry->m_kLink.m_pNext = &entry;
        else m_pHeadAllocatedEntry = &entry;
        entry.m_kLink = {m_pTailAllocatedEntry, nullptr};
        m_pTailAllocatedEntry = &entry;
        if (index > m_uiLastIndex) m_uiLastIndex = index;
        return entry.m_pObject;
    }

    void Remove(unsigned int id) {
        const auto index = id & indexMask;
        if (index >= Capacity()) return;
        auto& entry = m_kBlocks[index / InstancesPerBlock]->m_aEntries[index % InstancesPerBlock];
        if (!entry.m_pObject) return;
        std::destroy_at(entry.m_pObject);
        entry.m_pObject = nullptr;
        auto [prev, next] = entry.m_kLink;
        if (prev) prev->m_kLink.m_pNext = next;
        else m_pHeadAllocatedEntry = next;
        if (next) next->m_kLink.m_pPrev = prev;
        else m_pTailAllocatedEntry = prev;
        --m_uiCount;
    }

    void Clear() {
        for (auto* block : m_kBlocks) {
            for (auto& entry : block->m_aEntries) {
                if (!entry.m_pObject) continue;
                std::destroy_at(entry.m_pObject);
                entry.m_pObject = nullptr;
            }
        }
        m_uiCount = m_uiLastIndex = 0;
        m_pHeadAllocatedEntry = m_pTailAllocatedEntry = nullptr;
    }

protected:
    void Destroy() {
        Clear();
        for (auto* block : m_kBlocks) delete block;
        m_kBlocks.clear();
    }
    void Reserve(unsigned int count) {
        while (Capacity() < count && Capacity() <= indexMask) AddBlock();
    }
    void AddBlock() {
        if (Capacity() > indexMask) return;
        auto block = std::make_unique_for_overwrite<BlockHeader>();
        m_kBlocks.push_back(block.get());
        block.release();
    }

    BlockArray m_kBlocks;
    unsigned int m_uiCount = 0;
    unsigned int m_uiLastIndex = 0;
    BlockEntry* m_pHeadAllocatedEntry = nullptr;
    BlockEntry* m_pTailAllocatedEntry = nullptr;
};
