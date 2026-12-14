#pragma once

#include <EASTL/vector.h>
#include <cstdint>
#include <stdexcept>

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
        BlockEntry m_aEntries[BlockSize];
    };

public:
    class iterator {
    protected:
        BlockEntry* m_pkBlock;
    };

    class const_iterator {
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
