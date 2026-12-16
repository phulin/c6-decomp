#pragma once

#include <EASTL/vector.h>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>

// Slot lookup deliberately ignores the generation. The full-width invalid ID is distinct.
template<class T, unsigned BlockSize = 8, unsigned SlotBits = 16>
struct RecycledIDContainer {
private:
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
        BlockEntry m_aEntries[BlockSize]{};
        alignas(T) std::byte storage[BlockSize][sizeof(T)];
    };

public:
    class iterator {
    public:
        friend struct RecycledIDContainer;
        explicit iterator(BlockEntry* entry) : m_pkBlock(entry) {}
        bool operator==(const iterator&) const = default;
        T& operator*() const { return *m_pkBlock->m_pObject; }
        iterator& operator++() { m_pkBlock = m_pkBlock->m_kLink.m_pNext; return *this; }
    protected:
        BlockEntry* m_pkBlock;
    };

    class const_iterator {
    public:
        friend struct RecycledIDContainer;
        explicit const_iterator(const BlockEntry* entry) : m_pkBlock(entry) {}
        bool operator==(const const_iterator&) const = default;
        const T& operator*() const { return *m_pkBlock->m_pObject; }
        const_iterator& operator++() { m_pkBlock = m_pkBlock->m_kLink.m_pNext; return *this; }
    protected:
        const BlockEntry* m_pkBlock;
    };

    static_assert(SlotBits > 0 && SlotBits < 32 && BlockSize > 0);
    static constexpr std::uint32_t limit = 1u << SlotBits;
    static_assert(limit % BlockSize == 0);

    static constexpr std::uint32_t Slot(std::uint32_t id) { return id & (limit - 1); }

    static T* Find(auto& rows, std::uint32_t id) {
        if (id == UINT32_MAX) return nullptr;
        const auto slot = Slot(id);
        const auto it = rows.lower_bound(slot);
        return it != rows.end() && Slot(it->first) == slot ? &it->second : nullptr;
    }

    static std::uint32_t Capacity(std::size_t extent, const char* error) {
        if (extent > limit) throw std::length_error(error);
        return (static_cast<std::uint32_t>(extent) + BlockSize - 1) / BlockSize * BlockSize;
    }

    static void AddBlock(std::uint32_t& capacity, auto& free_slots) {
        if (capacity >= limit) return;
        const auto end = capacity + BlockSize;
        for (; capacity < end; ++capacity) free_slots.push_back(capacity);
    }

    static void ClearFreeSlots(auto& free_slots, std::uint32_t capacity) {
        free_slots.clear();
        for (std::uint32_t i = 0; i < capacity; ++i) free_slots.push_back(i);
    }

    // Linux XP2 template RecycledIDContainer.RecycledIDContainer
    RecycledIDContainer() = default;
    RecycledIDContainer(const RecycledIDContainer&) = delete;
    RecycledIDContainer& operator=(const RecycledIDContainer&) = delete;
    // Linux XP2 template RecycledIDContainer.~RecycledIDContainer
    ~RecycledIDContainer() { Destroy(); }

    iterator begin() { return iterator(m_pHeadAllocatedEntry); }
    iterator end() { return iterator(nullptr); }
    const_iterator begin() const { return const_iterator(m_pHeadAllocatedEntry); }
    const_iterator end() const { return const_iterator(nullptr); }
    unsigned size() const { return m_uiCount; }
    bool empty() const { return !m_uiCount; }
    // Linux XP2 template RecycledIDContainer.Capacity
    unsigned Capacity() const { return m_kBlocks.size() * BlockSize; }
    unsigned& Generation() { return m_uiCurrentIDBits; }
    unsigned Generation() const { return m_uiCurrentIDBits; }
    unsigned LastIndex() const { return m_uiLastIndex; }
    unsigned NextFree(unsigned index) const {
        if (index == UINT32_MAX) return index;
        if (index >= Capacity() || entry(index).m_pObject)
            throw std::invalid_argument("not a free recycled ID");
        return entry(index).m_uiPrev;
    }

    iterator Position(unsigned index) {
        return iterator(GetAtIndex(index) ? &entry(index) : nullptr);
    }
    const_iterator Position(unsigned index) const {
        return const_iterator(GetAtIndex(index) ? &entry(index) : nullptr);
    }
    iterator Previous(iterator it) {
        return iterator(it == end() ? m_pTailAllocatedEntry : it.m_pkBlock->m_kLink.m_pPrev);
    }
    const_iterator Previous(const_iterator it) const {
        return const_iterator(it == end() ? m_pTailAllocatedEntry : it.m_pkBlock->m_kLink.m_pPrev);
    }

    void Swap(RecycledIDContainer& other) {
        m_kBlocks.swap(other.m_kBlocks);
        std::swap(m_uiCount, other.m_uiCount);
        std::swap(m_uiLastIndex, other.m_uiLastIndex);
        std::swap(m_uiCurrentIDBits, other.m_uiCurrentIDBits);
        std::swap(m_uiHeadFreeEntry, other.m_uiHeadFreeEntry);
        std::swap(m_uiTailFreeEntry, other.m_uiTailFreeEntry);
        std::swap(m_pHeadAllocatedEntry, other.m_pHeadAllocatedEntry);
        std::swap(m_pTailAllocatedEntry, other.m_pTailAllocatedEntry);
    }

    unsigned FirstFree() const { return m_uiHeadFreeEntry; }

    T* Find(unsigned id) const {
        return id != UINT32_MAX && Slot(id) < Capacity() ? entry(Slot(id)).m_pObject : nullptr;
    }

    T& at(unsigned index) {
        if (auto* object = Find(index)) return *object;
        throw std::out_of_range("vacant recycled ID");
    }

    T& operator[](unsigned index) { return *AddAt(index); }

    // Linux XP2 template RecycledIDContainer.AddBlock
    void AddBlock() {
        const unsigned first = Capacity();
        if (first >= limit) return;
        auto block = std::make_unique_for_overwrite<BlockHeader>();
        m_kBlocks.push_back(block.get());
        block.release();
        if (m_uiTailFreeEntry != UINT32_MAX) entry(m_uiTailFreeEntry).m_uiPrev = first;
        else m_uiHeadFreeEntry = first;
        m_uiTailFreeEntry = first + BlockSize - 1;
        for (unsigned i = first; i < m_uiTailFreeEntry; ++i) entry(i).m_uiPrev = i + 1;
        entry(m_uiTailFreeEntry).m_uiPrev = UINT32_MAX;
    }

    // Linux XP2 template RecycledIDContainer.Reserve
    void Reserve(unsigned count) {
        if (count > limit) throw std::length_error("recycled ID capacity");
        while (Capacity() < count) AddBlock();
    }

    // Linux XP2 template RecycledIDContainer.AddAt
    template<class... Args>
    T* AddAt(unsigned id, Args&&... args) {
        const unsigned index = Slot(id);
        Reserve(index + 1);
        auto& slot = entry(index);
        if (slot.m_pObject) return slot.m_pObject;

        unsigned previous = UINT32_MAX;
        auto* link = &m_uiHeadFreeEntry;
        while (*link != index) {
            if (*link == UINT32_MAX) throw std::logic_error("missing free recycled ID");
            previous = *link;
            link = &entry(previous).m_uiPrev;
        }
        auto* storage = m_kBlocks[index / BlockSize]->storage[index % BlockSize];
        auto* object = ::new (storage) T(std::forward<Args>(args)...);
        *link = slot.m_uiPrev;
        if (m_uiTailFreeEntry == index) m_uiTailFreeEntry = previous;

        // The live list is ordered by slot index even when a stream supplied
        // a different order for the free list.
        BlockEntry* next = nullptr;
        for (unsigned i = index + 1; i <= m_uiLastIndex; ++i)
            if (entry(i).m_pObject) { next = &entry(i); break; }
        auto* prev = next ? next->m_kLink.m_pPrev : m_pTailAllocatedEntry;
        slot.m_pObject = object;
        slot.m_kLink = {prev, next};
        if (prev) prev->m_kLink.m_pNext = &slot;
        else m_pHeadAllocatedEntry = &slot;
        if (next) next->m_kLink.m_pPrev = &slot;
        else m_pTailAllocatedEntry = &slot;
        ++m_uiCount;
        if (index > m_uiLastIndex) m_uiLastIndex = index;
        return object;
    }

    // Linux XP2 template RecycledIDContainer.GetAtIndex
    T* GetAtIndex(int index) const {
        return unsigned(index) < Capacity() ? entry(unsigned(index)).m_pObject : nullptr;
    }

    // The simulation needs the ID while constructing the object. Only
    // advance the generation after construction has succeeded.
    unsigned NextID() {
        if (m_uiHeadFreeEntry == UINT32_MAX) AddBlock();
        return (m_uiCurrentIDBits + limit) | m_uiHeadFreeEntry;
    }

    // Linux XP2 template RecycledIDContainer.Add
    unsigned Add(T** result) {
        const auto id = NextID();
        if (m_uiHeadFreeEntry == UINT32_MAX) return UINT32_MAX;
        auto* object = AddAt(id);
        if (result) *result = object;
        m_uiCurrentIDBits += limit;
        return id;
    }

    // Linux XP2 template RecycledIDContainer.Remove
    bool Remove(unsigned id) {
        const unsigned index = Slot(id);
        if (index >= Capacity()) return false;
        auto& slot = entry(index);
        if (!slot.m_pObject) return false;
        std::destroy_at(slot.m_pObject);
        slot.m_pObject = nullptr;
        auto [prev, next] = slot.m_kLink;
        if (prev) prev->m_kLink.m_pNext = next;
        else m_pHeadAllocatedEntry = next;
        if (next) next->m_kLink.m_pPrev = prev;
        else m_pTailAllocatedEntry = prev;
        slot.m_uiPrev = m_uiHeadFreeEntry;
        m_uiHeadFreeEntry = index;
        if (m_uiTailFreeEntry == UINT32_MAX) m_uiTailFreeEntry = index;
        --m_uiCount;
        return true;
    }

    // Linux XP2 template RecycledIDContainer.Clear
    void Clear() {
        unsigned index = 0;
        for (auto* block : m_kBlocks) {
            for (auto& slot : block->m_aEntries) {
                if (slot.m_pObject) std::destroy_at(slot.m_pObject);
                slot.m_pObject = nullptr;
                slot.m_uiPrev = ++index;
            }
        }
        m_uiHeadFreeEntry = index ? 0 : UINT32_MAX;
        m_uiTailFreeEntry = index - 1;
        if (index) entry(index - 1).m_uiPrev = UINT32_MAX;
        m_uiCount = m_uiLastIndex = m_uiCurrentIDBits = 0;
        m_pHeadAllocatedEntry = m_pTailAllocatedEntry = nullptr;
    }

    // Linux XP2 template RecycledIDContainer.Destroy
    void Destroy() {
        Clear();
        for (auto* block : m_kBlocks) delete block;
        m_kBlocks.clear();
        m_uiHeadFreeEntry = m_uiTailFreeEntry = UINT32_MAX;
    }

    std::vector<unsigned> FreeIndices() const {
        std::vector<unsigned> indices;
        for (auto i = FirstFree(); i != UINT32_MAX; i = entry(i).m_uiPrev)
            indices.push_back(i);
        return indices;
    }

    template<class Index>
    void RestoreFreeIndices(const std::vector<Index>& indices) {
        if (indices.size() != Capacity() - size()) throw std::invalid_argument("free ID count");
        std::vector<bool> seen(Capacity());
        for (auto i : indices) {
            if (i >= Capacity() || seen[i] || entry(i).m_pObject) throw std::invalid_argument("invalid free ID");
            seen[i] = true;
        }
        auto* link = &m_uiHeadFreeEntry;
        for (auto i : indices) {
            *link = i;
            link = &entry(i).m_uiPrev;
        }
        *link = UINT32_MAX;
        m_uiTailFreeEntry = indices.empty() ? UINT32_MAX : indices.back();
    }

private:
    BlockEntry& entry(unsigned i) const {
        return m_kBlocks[i / BlockSize]->m_aEntries[i % BlockSize];
    }

protected:
    // XP2 RecycledIDContainer.h, empty state from the unit constructor at 0x2ba9800.
    using BlockArray = eastl::vector<BlockHeader*>;
    BlockArray m_kBlocks;  // 0x0
    unsigned int m_uiCount = 0;  // 0x20
    unsigned int m_uiLastIndex = 0;  // 0x24
    unsigned int m_uiCurrentIDBits = 0;  // 0x28
    unsigned int m_uiHeadFreeEntry = UINT32_MAX;  // 0x2c
    unsigned int m_uiTailFreeEntry = UINT32_MAX;  // 0x30
    BlockEntry* m_pHeadAllocatedEntry = nullptr;  // 0x38
    BlockEntry* m_pTailAllocatedEntry = nullptr;  // 0x40
};
