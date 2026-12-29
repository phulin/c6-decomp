#pragma once

#include "Reconstruction/src/Types/StaticArrayIterators.inl"

namespace Types {

// Linux XP2 RVA 0x2c489c0
template<class T, size_t N>
void StaticArray<T, N>::fill(const T& value) {
    for (auto& element : m_aData) element = value;
}

// Linux XP2 RVA 0x2707370
template<class T, size_t N>
T& StaticArray<T, N>::at(size_t i) {
    return m_aData[i];
}

// Linux XP2 RVA 0x206fcf0
template<class T, size_t N>
const T& StaticArray<T, N>::at(size_t i) const {
    return m_aData[i];
}

// Linux XP2 RVA 0x204bed0
template<class T, size_t N>
T& StaticArray<T, N>::operator[](size_t i) { return at(i); }

// Linux XP2 RVA 0x206fce0
template<class T, size_t N>
const T& StaticArray<T, N>::operator[](size_t i) const { return at(i); }

template<class T, size_t N>
uint StaticArray<T, N>::size() const { return N; }

} // namespace Types
