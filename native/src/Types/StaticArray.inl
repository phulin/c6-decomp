#pragma once

#include "Types/StaticArray.hpp"

namespace Types {

// Linux XP2 RVA 0x2707370
template<class T, size_t N>
T& StaticArray<T, N>::at(size_t i) {
    return m_aData[i];
}

template<class T, size_t N>
T& StaticArray<T, N>::operator[](size_t i) { return m_aData[i]; }

template<class T, size_t N>
const T& StaticArray<T, N>::operator[](size_t i) const { return m_aData[i]; }

template<class T, size_t N>
uint StaticArray<T, N>::size() const { return N; }

template<class T, size_t N>
T* StaticArray<T, N>::begin() { return m_aData; }

template<class T, size_t N>
const T* StaticArray<T, N>::begin() const { return m_aData; }

template<class T, size_t N>
T* StaticArray<T, N>::end() { return m_aData + N; }

template<class T, size_t N>
const T* StaticArray<T, N>::end() const { return m_aData + N; }

} // namespace Types
