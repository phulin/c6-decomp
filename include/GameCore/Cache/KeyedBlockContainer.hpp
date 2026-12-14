#pragma once

#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.hpp"
#include "XP2/Types.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

namespace GameCore::Cache {

template<class T, int BLOCK_SIZE>
class KeyedBlockContainer {
    using KeyType = unsigned int;
    // Block counts from XP2 Types::StaticArray. Some host payloads still have
    // incomplete layouts, so use the native byte budget for reserve accounting.
    static constexpr unsigned entriesPerBlock =
        std::is_same_v<T, BlockAllocatorEventStreamNodePolicy<GameEras::EventStream::Entry>> ? 2 : 16;
    static_assert(BLOCK_SIZE > 0 && BLOCK_SIZE % entriesPerBlock == 0);

    struct ReleaseBlock {
        void operator()(T* block) const noexcept {
            std::allocator<T>{}.deallocate(block, entriesPerBlock);
        }
    };
    using Block = std::unique_ptr<T[], ReleaseBlock>;
    using XRef = std::pair<KeyType, T*>;

public:
    static constexpr KeyType INVALID_KEY = std::numeric_limits<KeyType>::max();

    // Linux XP2 template KeyedBlockContainer.constructor
    KeyedBlockContainer() = default;

    // Linux XP2 template KeyedBlockContainer.destructor
    ~KeyedBlockContainer() = default;

    KeyedBlockContainer(const KeyedBlockContainer&) = delete;
    KeyedBlockContainer& operator=(const KeyedBlockContainer&) = delete;

    // Linux XP2 template KeyedBlockContainer.Alloc
    KeyType Alloc() { return allocate(); }

    // Linux XP2 template KeyedBlockContainer.AllocMove
    KeyType Alloc(T&& x) { return allocate(std::move(x)); }

    // Linux XP2 template KeyedBlockContainer.is_element_valid
    bool is_element_valid(KeyType key) const {
        const auto found = lowerBound(key);
        return found != m_kXRef.end() && found->first == key;
    }

    // Linux XP2 template KeyedBlockContainer.size
    unsigned size() const { return capacity() - static_cast<unsigned>(freeSlots.size()); }

    // Linux XP2 template KeyedBlockContainer.capacity
    unsigned capacity() const { return static_cast<unsigned>(blocks.size()) * entriesPerBlock; }

    // Linux XP2 template KeyedBlockContainer.clear
    void clear() {
        // FreeAll visits the newest block first, in descending slot order.
        // Keep free links outside inactive T objects so no dead node is read.
        if (size()) {
            const std::less<T*> before;
            std::sort(freeSlots.begin(), freeSlots.end(), before);
            for (auto block = blocks.rbegin(); block != blocks.rend(); ++block) {
                for (unsigned i = entriesPerBlock; i-- > 0;) {
                    T* node = block->get() + i;
                    if (!std::binary_search(freeSlots.begin(), freeSlots.end(), node, before))
                        std::destroy_at(node);
                }
            }
        }
        while (!blocks.empty()) blocks.pop_back();
        decltype(blocks){}.swap(blocks);
        decltype(freeSlots){}.swap(freeSlots);
        decltype(m_kXRef){}.swap(m_kXRef);
        m_kNextKey = 0;
        m_uiMaxAllocated = 0;
    }

    // Linux XP2 template KeyedBlockContainer.destroy
    void destroy() { clear(); }

    // Linux XP2 template KeyedBlockContainer.entry_size
    unsigned entry_size() const { return BLOCK_SIZE / entriesPerBlock; }

    // Linux XP2 template KeyedBlockContainer.max_allocated
    unsigned max_allocated() const { return m_uiMaxAllocated; }

    // Linux XP2 template KeyedBlockContainer.max_reserve
    void max_reserve(unsigned limit) {
        if (size()) return;
        if (!limit) destroy();
        else (void)capacity();
    }

    // Linux XP2 template KeyedBlockContainer.Free
    void Free(KeyType key) {
        if (auto* slot = FindAndRemove(key)) {
            std::destroy_at(slot);
            freeSlots.push_back(slot);
        }
    }

    // Linux XP2 template KeyedBlockContainer.index
    T& operator[](KeyType key) { return *lowerBound(key)->second; }

protected:
    // Linux XP2 template KeyedBlockContainer.FindAndRemove
    T* FindAndRemove(KeyType key) {
        const auto found = lowerBound(key);
        if (found == m_kXRef.end() || found->first != key) return nullptr;
        T* slot = found->second;
        m_kXRef.erase(found);
        return slot;
    }

    // Linux XP2 template KeyedBlockContainer.UpdateMaxAllocated
    void UpdateMaxAllocated() {
        m_uiMaxAllocated = std::max(m_uiMaxAllocated, size());
    }

private:
    static bool beforeKey(const XRef& entry, KeyType id) { return entry.first < id; }

    auto lowerBound(KeyType key) const {
        return std::lower_bound(m_kXRef.begin(), m_kXRef.end(), key, beforeKey);
    }

    template<class... Args>
    KeyType allocate(Args&&... args) {
        if (freeSlots.empty()) {
            try {
                Block block(std::allocator<T>{}.allocate(entriesPerBlock));
                freeSlots.reserve(capacity() + entriesPerBlock);
                blocks.push_back(std::move(block));
            } catch (const std::bad_alloc&) {
                return INVALID_KEY;
            }
            for (unsigned i = entriesPerBlock; i-- > 0;)
                freeSlots.push_back(blocks.back().get() + i);
        }
        T* slot = freeSlots.back();
        std::construct_at(slot, std::forward<Args>(args)...);
        freeSlots.pop_back();
        if constexpr (sizeof...(Args) == 0) {
            slot->ALLOC_SetDeleted(false);
            slot->ALLOC_SetNext(freeSlots.empty() ? nullptr : freeSlots.back());
        }
        auto found = std::lower_bound(m_kXRef.begin(), m_kXRef.end(), m_kNextKey, beforeKey);
        if (found != m_kXRef.end() && found->first == m_kNextKey)
            found->second = slot;
        else
            m_kXRef.emplace(found, m_kNextKey, slot);
        const KeyType key = m_kNextKey++;
        UpdateMaxAllocated();
        return key;
    }

    std::vector<Block> blocks;
    std::vector<T*> freeSlots;
    std::vector<XRef> m_kXRef;
    KeyType m_kNextKey = 0;
    unsigned m_uiMaxAllocated = 0;
};

} // namespace GameCore::Cache
