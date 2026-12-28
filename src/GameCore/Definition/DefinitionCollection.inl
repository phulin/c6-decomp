#pragma once

#include "GameCore/Definition/DefinitionCollection.hpp"

#include <utility>

namespace GameCore::Definition {

// Linux XP2 template DefinitionCollection.DefinitionCollection
template<class T>
DefinitionCollection<T>::DefinitionCollection() = default;

// Linux XP2 template DefinitionCollection.~DefinitionCollection
template<class T>
DefinitionCollection<T>::~DefinitionCollection() {
    clear();
}

template<class T>
DefinitionCollection<T>::DefinitionCollection(DefinitionCollection&&) = default;

template<class T>
DefinitionCollection<T>& DefinitionCollection<T>::operator=(DefinitionCollection&& rhs) {
    if (this != &rhs) {
        clear();
        m_Definitions = std::move(rhs.m_Definitions);
    }
    return *this;
}

// Linux XP2 template DefinitionCollection.clear
template<class T>
void DefinitionCollection<T>::clear() {
    for (auto* row : m_Definitions) delete row;
    m_Definitions.clear();
}

// Linux XP2 template DefinitionCollection.reserve
template<class T>
void DefinitionCollection<T>::reserve(uint32_t count) {
    m_Definitions.reserve(count);
}

// Linux XP2 template DefinitionCollection.push_back
template<class T>
void DefinitionCollection<T>::push_back(T* value) {
    m_Definitions.emplace_back(std::move(value));
}

// Linux XP2 template DefinitionCollection.begin
template<class T>
auto DefinitionCollection<T>::begin() -> iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollection<T>::begin() const -> const_iterator {
    return m_Definitions.begin();
}

template<class T>
auto DefinitionCollection<T>::cbegin() const -> const_iterator {
    return m_Definitions.cbegin();
}

// Linux XP2 template DefinitionCollection.end
template<class T>
auto DefinitionCollection<T>::end() -> iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollection<T>::end() const -> const_iterator {
    return m_Definitions.end();
}

template<class T>
auto DefinitionCollection<T>::cend() const -> const_iterator {
    return m_Definitions.cend();
}

// Linux XP2 template DefinitionCollection.At
template<class T>
const T* DefinitionCollection<T>::At(uint32_t index) const {
    return index < m_Definitions.size() ? m_Definitions[index] : nullptr;
}

// Linux XP2 template DefinitionCollection.AtRow
template<class T>
const T* DefinitionCollection<T>::AtRow(int32_t rowid) const {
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

// Linux XP2 template DefinitionCollection.size
template<class T>
uint32_t DefinitionCollection<T>::size() const {
    return static_cast<uint32_t>(m_Definitions.size());
}

// Linux XP2 template DefinitionCollection.GetCount
template<class T>
uint32_t DefinitionCollection<T>::GetCount() const {
    return size();
}

} // namespace GameCore::Definition
