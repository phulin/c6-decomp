#pragma once

#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "ASL/StdLib/Lower_bound.inl"

#include <algorithm>
#include <utility>

namespace GameCore::Definition {

// Linux XP2 template DefinitionCollectionWithTypeIndex.DefinitionCollectionWithTypeIndex
template<class T>
DefinitionCollectionWithTypeIndex<T>::DefinitionCollectionWithTypeIndex() = default;

// Linux XP2 template DefinitionCollectionWithTypeIndex.~DefinitionCollectionWithTypeIndex
template<class T>
DefinitionCollectionWithTypeIndex<T>::~DefinitionCollectionWithTypeIndex() {
    clear();
}

template<class T>
DefinitionCollectionWithTypeIndex<T>::DefinitionCollectionWithTypeIndex(DefinitionCollectionWithTypeIndex&&) = default;

template<class T>
DefinitionCollectionWithTypeIndex<T>& DefinitionCollectionWithTypeIndex<T>::operator=(DefinitionCollectionWithTypeIndex&& rhs) {
    if (this != &rhs) {
        clear();
        m_Definitions = std::move(rhs.m_Definitions);
        m_DefinitionsByHash = std::move(rhs.m_DefinitionsByHash);
    }
    return *this;
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.clear
template<class T>
void DefinitionCollectionWithTypeIndex<T>::clear() {
    for (auto* row : m_Definitions) delete row;
    m_Definitions.clear();
    m_DefinitionsByHash.clear();
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.reserve
template<class T>
void DefinitionCollectionWithTypeIndex<T>::reserve(uint32_t count) {
    m_Definitions.reserve(count);
    m_DefinitionsByHash.reserve(count);
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.push_back
template<class T>
void DefinitionCollectionWithTypeIndex<T>::push_back(T* value) {
    if (!value) return;
    m_Definitions.emplace_back(value);
    // Insert before equal hashes so the most recent match wins.
    const auto where = ASL::StdLib::Lower_bound::lower_bound(
        m_DefinitionsByHash.begin(), m_DefinitionsByHash.end(), value,
        // Linux XP2 template DefinitionCollectionWithTypeIndex.RowLessRow
        [](const T* lhs, const T* rhs) {
            const auto left = static_cast<uint32_t>(lhs->GetTypeHash());
            return left < static_cast<uint32_t>(rhs->GetTypeHash());
        });
    m_DefinitionsByHash.emplace(where, value);
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.begin
template<class T>
auto DefinitionCollectionWithTypeIndex<T>::begin() -> iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::begin() const -> const_iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::cbegin() const -> const_iterator {
    return m_Definitions.cbegin();
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.end
template<class T>
auto DefinitionCollectionWithTypeIndex<T>::end() -> iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::end() const -> const_iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollectionWithTypeIndex<T>::cend() const -> const_iterator {
    return m_Definitions.cend();
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.At
template<class T>
const T* DefinitionCollectionWithTypeIndex<T>::At(uint32_t index) const {
    return index < m_Definitions.size() ? m_Definitions[index] : nullptr;
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.AtRow
template<class T>
const T* DefinitionCollectionWithTypeIndex<T>::AtRow(int32_t rowid) const {
    const T* result = nullptr;
    auto row = m_Definitions.begin();
    const auto end = m_Definitions.end();
    while (row != end) {
        if ((*row)->GetDatabaseRowId() == rowid) {
            result = *row;
            break;
        }
        ++row;
    }
    return result;
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.size
template<class T>
uint32_t DefinitionCollectionWithTypeIndex<T>::size() const {
    return static_cast<uint32_t>(m_Definitions.size());
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.GetCount
template<class T>
uint32_t DefinitionCollectionWithTypeIndex<T>::GetCount() const {
    return size();
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.Find
template<class T>
const T* DefinitionCollectionWithTypeIndex<T>::Find(uint32_t key) const {
    if (key < m_Definitions.size()) return m_Definitions[key];
    const auto first = ASL::StdLib::Lower_bound::lower_bound(
        m_DefinitionsByHash.begin(), m_DefinitionsByHash.end(), key,
        // Linux XP2 template DefinitionCollectionWithTypeIndex.RowLessKey
        [](const T* row, uint32_t hash) {
            return static_cast<uint32_t>(row->GetTypeHash()) < hash;
        });
    const auto last = std::upper_bound(first, m_DefinitionsByHash.end(), key,
        // Linux XP2 template DefinitionCollectionWithTypeIndex.KeyLessRow
        [](uint32_t hash, const T* row) {
            return hash < static_cast<uint32_t>(row->GetTypeHash());
        });
    return first == last ? nullptr : *first;
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.FindByName
template<class T>
const T* DefinitionCollectionWithTypeIndex<T>::Find(const char* name) const {
    return Find(Utilities::MakeHash(name));
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.FindIndex
template<class T>
int32_t DefinitionCollectionWithTypeIndex<T>::FindIndex(uint32_t key) const {
    const auto* row = Find(key);
    return row ? static_cast<int32_t>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 template DefinitionCollectionWithTypeIndex.FindIndexByName
template<class T>
int32_t DefinitionCollectionWithTypeIndex<T>::FindIndex(const char* name) const {
    return FindIndex(Utilities::MakeHash(name));
}

} // namespace GameCore::Definition
