#pragma once

#include <cstdint>
#include <stdexcept>

namespace c6 {

// Slot lookup deliberately ignores the generation. The full-width invalid ID is distinct.
template<class T, unsigned BlockSize = 8, unsigned SlotBits = 16>
struct RecycledIDContainer {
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
};
} // namespace c6
