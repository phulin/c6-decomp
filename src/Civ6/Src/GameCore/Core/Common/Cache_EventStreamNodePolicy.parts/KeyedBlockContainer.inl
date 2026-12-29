#pragma once

#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/CustomIterableBlockAllocator.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include <utility>

namespace GameCore::Cache {

// Linux XP2 template KeyedBlockContainer.constructor
template<class T, int N>
KeyedBlockContainer<T, N>::KeyedBlockContainer()
    : m_kAllocator({}), m_kNextKey(0), m_uiMaxAllocated(0) {}

// Linux XP2 template KeyedBlockContainer.destructor
template<class T, int N>
KeyedBlockContainer<T, N>::~KeyedBlockContainer() = default;

// Linux XP2 template KeyedBlockContainer.Alloc
template<class T, int N>
uint KeyedBlockContainer<T, N>::Alloc() {
    KeyType key = INVALID_KEY;
    T* slot = m_kAllocator.Alloc();
    if (slot) {
        m_kXRef[m_kNextKey] = slot;
        key = m_kNextKey++;
        UpdateMaxAllocated();
    }
    return key;
}

// Linux XP2 template KeyedBlockContainer.AllocMove
template<class T, int N>
uint KeyedBlockContainer<T, N>::Alloc(T&& x) {
    KeyType key = INVALID_KEY;
    T* slot = m_kAllocator.Alloc(std::move(x));
    if (slot) {
        m_kXRef[m_kNextKey] = slot;
        key = m_kNextKey++;
        UpdateMaxAllocated();
    }
    return key;
}

// Linux XP2 template KeyedBlockContainer.is_element_valid
template<class T, int N>
bool KeyedBlockContainer<T, N>::is_element_valid(KeyType key) const {
    return m_kXRef.find(key) != m_kXRef.end();
}

// Linux XP2 template KeyedBlockContainer.size
template<class T, int N>
uint KeyedBlockContainer<T, N>::size() const {
    return m_kAllocator.size();
}

// Linux XP2 template KeyedBlockContainer.capacity
template<class T, int N>
uint KeyedBlockContainer<T, N>::capacity() const {
    return m_kAllocator.Capacity();
}

// Linux XP2 template KeyedBlockContainer.clear
template<class T, int N>
void KeyedBlockContainer<T, N>::clear() {
    m_kAllocator.Clear();
    m_kXRef.clear();
    m_kXRef = XREF_CONTAINER();
    m_kNextKey = 0;
    m_uiMaxAllocated = 0;
}

// Linux XP2 template KeyedBlockContainer.destroy
template<class T, int N>
void KeyedBlockContainer<T, N>::destroy() {
    clear();
}

// Linux XP2 template KeyedBlockContainer.entry_size
template<class T, int N>
uint KeyedBlockContainer<T, N>::entry_size() const {
    return sizeof(T);
}

// Linux XP2 template KeyedBlockContainer.max_allocated
template<class T, int N>
uint KeyedBlockContainer<T, N>::max_allocated() const {
    return m_uiMaxAllocated;
}

// Linux XP2 template KeyedBlockContainer.max_reserve
template<class T, int N>
void KeyedBlockContainer<T, N>::max_reserve(uint limit) {
    if (size()) return;
    if (limit) (void)capacity();
    else destroy();
}

// Linux XP2 template KeyedBlockContainer.Free
template<class T, int N>
void KeyedBlockContainer<T, N>::Free(KeyType key) {
    if (auto* slot = FindAndRemove(key)) m_kAllocator.Free(slot);
}

// Linux XP2 template KeyedBlockContainer.index
template<class T, int N>
T& KeyedBlockContainer<T, N>::operator[](KeyType key) {
    return *m_kXRef.find(key)->second;
}

// Linux XP2 template KeyedBlockContainer.FindAndRemove
template<class T, int N>
T* KeyedBlockContainer<T, N>::FindAndRemove(KeyType key) {
    auto found = m_kXRef.find(key);
    if (found != m_kXRef.end()) {
        T* slot = found->second;
        m_kXRef.erase(found);
        return slot;
    }
    return nullptr;
}

// Linux XP2 template KeyedBlockContainer.UpdateMaxAllocated
template<class T, int N>
void KeyedBlockContainer<T, N>::UpdateMaxAllocated() {
    const auto count = size();
    if (count > m_uiMaxAllocated) m_uiMaxAllocated = count;
}

} // namespace GameCore::Cache
