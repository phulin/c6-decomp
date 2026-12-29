#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include <utility>

namespace GameCore::Definition {

// Linux XP2 template DefinitionReferenceCollection.DefinitionReferenceCollection
template<class T>
DefinitionReferenceCollection<T>::DefinitionReferenceCollection() = default;

// Linux XP2 template DefinitionReferenceCollection.~DefinitionReferenceCollection
template<class T>
DefinitionReferenceCollection<T>::~DefinitionReferenceCollection() = default;

template<class T>
DefinitionReferenceCollection<T>::DefinitionReferenceCollection(const DefinitionReferenceCollection&) = default;

template<class T>
DefinitionReferenceCollection<T>& DefinitionReferenceCollection<T>::operator=(const DefinitionReferenceCollection&) = default;

template<class T>
DefinitionReferenceCollection<T>::DefinitionReferenceCollection(DefinitionReferenceCollection&&) = default;

// Linux XP2 template DefinitionReferenceCollection.operator=
template<class T>
DefinitionReferenceCollection<T>& DefinitionReferenceCollection<T>::operator=(DefinitionReferenceCollection&& rhs) {
    if (this != &rhs) m_Items = std::move(rhs.m_Items);
    return *this;
}

// Linux XP2 template DefinitionReferenceCollection.push_back
template<class T>
void DefinitionReferenceCollection<T>::push_back(const T* value) {
    m_Items.emplace_back(std::move(value));
}

template<class T>
auto DefinitionReferenceCollection<T>::begin() -> iterator {
    return m_Items.begin();
}

// Linux XP2 template DefinitionReferenceCollection.begin
template<class T>
auto DefinitionReferenceCollection<T>::begin() const -> const_iterator {
    return m_Items.begin();
}

template<class T>
auto DefinitionReferenceCollection<T>::cbegin() const -> const_iterator {
    return m_Items.cbegin();
}

template<class T>
auto DefinitionReferenceCollection<T>::end() -> iterator {
    return m_Items.end();
}

// Linux XP2 template DefinitionReferenceCollection.end
template<class T>
auto DefinitionReferenceCollection<T>::end() const -> const_iterator {
    return m_Items.end();
}

template<class T>
auto DefinitionReferenceCollection<T>::cend() const -> const_iterator {
    return m_Items.cend();
}

// Linux XP2 template DefinitionReferenceCollection.At
template<class T>
const T* DefinitionReferenceCollection<T>::At(uint32 index) const {
    return index < m_Items.size() ? m_Items[index] : nullptr;
}

// Linux XP2 template DefinitionReferenceCollection.Contains
template<class T>
bool DefinitionReferenceCollection<T>::Contains(const T* ref) const {
    for (const auto* item : m_Items) {
        if (item == ref) return true;
    }
    return false;
}

// Linux XP2 template DefinitionReferenceCollection.GetCount
template<class T>
uint32 DefinitionReferenceCollection<T>::GetCount() const {
    return static_cast<uint32>(m_Items.size());
}

} // namespace GameCore::Definition
