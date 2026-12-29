#pragma once

#include "CivTech/Libs/Types/Types_Array.h"

namespace Types {

template<class T, size_t N>
T* StaticArray<T, N>::begin() { return m_aData; }

template<class T, size_t N>
const T* StaticArray<T, N>::begin() const { return m_aData; }

template<class T, size_t N>
T* StaticArray<T, N>::end() { return m_aData + N; }

template<class T, size_t N>
const T* StaticArray<T, N>::end() const { return m_aData + N; }

} // namespace Types
