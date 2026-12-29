#pragma once

#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <utility>

namespace GameCore::Map {
namespace {

// Linux XP2 RVA 0x2bcffd0
template<class T>
SparseAttributeTable<T>::SparseAttributeTable() : m_iWidth(0), m_iHeight(0) {}

// Linux XP2 RVA 0x2bd0080
template<class T>
void SparseAttributeTable<T>::Initialize(uint width, uint height) {
    m_iWidth = width;
    m_iHeight = height;
    m_aIndices.set_capacity(m_iWidth * m_iHeight);
    m_aIndices.clear();
    m_aIndices.resize(width * height, 0);
}

// Linux XP2 RVA 0x2bd03d0
template<class T>
uint SparseAttributeTable<T>::GetWidth() const { return m_iWidth; }

// Linux XP2 RVA 0x2bd03e0
template<class T>
uint SparseAttributeTable<T>::GetHeight() const { return m_iHeight; }

// Linux XP2 RVA 0x2bd03f0
// Linux XP2 RVA 0x2ccc790
template<class T>
uint SparseAttributeTable<T>::GetInstanceCount() const { return m_kAttributes.size(); }

// Linux XP2 RVA 0x2bd0340
template<class T>
void SparseAttributeTable<T>::Reserve(uint amount) { m_kAttributes.reserve(amount); }

// Linux XP2 RVA 0x2bd0430
template<class T>
const T* SparseAttributeTable<T>::GetAt(int plot) const {
    if (uint(plot) >= m_aIndices.size()) return nullptr;
    const unsigned short index = m_aIndices[plot];
    return index ? &m_kAttributes[index - 1] : nullptr;
}

// Linux XP2 RVA 0x2bd0490
template<class T>
const T* SparseAttributeTable<T>::GetAt(int x, int y) const {
    return GetAt(x + m_iWidth * y);
}

// Linux XP2 RVA 0x2bd08e0
template<class T>
const T* SparseAttributeTable<T>::GetAtInstanceIndex(uint index) const {
    return index < m_kAttributes.size() ? &m_kAttributes[index] : nullptr;
}

// Linux XP2 RVA 0x2bd0b70
template<class T>
T* SparseAttributeTable<T>::EditAt(int plot) {
    if (uint(plot) >= m_aIndices.size()) return nullptr;
    const unsigned short index = m_aIndices[plot];
    return index ? &m_kAttributes[index - 1] : nullptr;
}

// Linux XP2 RVA 0x2bd0570
template<class T>
T* SparseAttributeTable<T>::EditAt(const PlotCoord& location) {
    return EditAt(location.x + location.y * m_iWidth);
}

// Linux XP2 RVA 0x2bd0350
template<class T>
T* SparseAttributeTable<T>::AddAt(int plot) {
    if (uint(plot) >= m_aIndices.size()) return nullptr;
    const unsigned short index = m_aIndices[plot];
    if (index) return &m_kAttributes[index - 1];
    m_kAttributes.push_back();
    m_aIndices[plot] = static_cast<unsigned short>(m_kAttributes.size());
    return &m_kAttributes.back();
}

// Linux XP2 RVA 0x2bd0580
template<class T>
T* SparseAttributeTable<T>::AddAt(const PlotCoord& location) {
    return AddAt(location.x + location.y * m_iWidth);
}

// Linux XP2 RVA 0x2bd0bc0
template<class T>
void SparseAttributeTable<T>::RemoveAt(int plot) {
    if (uint(plot) >= m_aIndices.size()) return;
    const unsigned short index = m_aIndices[plot];
    if (!index) return;
    m_aIndices[plot] = 0;

    // Indices are one-based. Move the last row into the hole and fix its references.
    const uint last = m_kAttributes.size();
    if (index != last) {
        m_kAttributes[index - 1] = std::move(m_kAttributes.back());
        for (auto it = m_aIndices.begin(); it != m_aIndices.end(); ++it)
            if (*it == last) *it = index;
    }
    m_kAttributes.pop_back();
}

// Linux XP2 RVA 0x2bd07a0
template<class T>
void SparseAttributeTable<T>::RemoveAt(const PlotCoord& location) {
    RemoveAt(location.x + location.y * m_iWidth);
}

// Linux XP2 RVA 0x2bd08b0
template<class T>
auto SparseAttributeTable<T>::begin() -> iterator { return m_kAttributes.begin(); }

// Linux XP2 RVA 0x2bd08c0
template<class T>
auto SparseAttributeTable<T>::end() -> iterator { return m_kAttributes.end(); }

// Linux XP2 RVA 0x2bd0400
template<class T>
auto SparseAttributeTable<T>::begin() const -> const_iterator { return m_kAttributes.begin(); }

// Linux XP2 RVA 0x2bd0410
template<class T>
auto SparseAttributeTable<T>::end() const -> const_iterator { return m_kAttributes.end(); }

} // namespace
} // namespace GameCore::Map
