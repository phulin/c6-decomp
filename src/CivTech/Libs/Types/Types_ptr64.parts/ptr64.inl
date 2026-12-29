#pragma once

#include "CivTech/Libs/Types/Types_ptr64.h"
#include "CivTech/Libs/Types/Types_ptr64.parts/Storage.inl"

namespace Types {

template<class T>
ptr64<T>::ptr64() = default;

// Linux XP2 RVA 0x1fcdc20
template<class T>
ptr64<T>::ptr64(T* ptr) { m_Storage.ptr = ptr; }

// Linux XP2 RVA 0x1fce560
template<class T>
ptr64<T>& ptr64<T>::operator=(T* ptr) {
    m_Storage.ptr = ptr;
    return *this;
}

// Linux XP2 RVA 0x1fcdab0
template<class T>
ptr64<T>::operator T*() const { return m_Storage.ptr; }

template<class T>
T* ptr64<T>::operator->() const { return m_Storage.ptr; }

// Linux XP2 RVA 0x1fcec60
template<class T>
T& ptr64<T>::operator*() const { return *m_Storage.ptr; }

// Linux XP2 RVA 0x2d47d80
template<class T>
T** ptr64<T>::ReferencePtr() { return &m_Storage.ptr; }

// Linux XP2 RVA 0x1fce620
template<class T>
T* const* ptr64<T>::ReferencePtr() const { return &m_Storage.ptr; }

} // namespace Types
