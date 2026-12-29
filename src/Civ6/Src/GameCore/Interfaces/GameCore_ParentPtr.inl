#pragma once

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore {

// Linux XP2 template ParentPtr.ParentPtr
template<class T>
ParentPtr<T>::ParentPtr() : m_ptr(nullptr) {}

// Linux XP2 template ParentPtr.ParentPtrValue
template<class T>
ParentPtr<T>::ParentPtr(T* ptr) : m_ptr(ptr) {}

// Linux XP2 template ParentPtr.ParentPtrCopy
template<class T>
ParentPtr<T>::ParentPtr(const ParentPtr&) = default;

// Linux XP2 template ParentPtr.~ParentPtr
template<class T>
ParentPtr<T>::~ParentPtr() = default;

// Linux XP2 template ParentPtr.operator=Copy
template<class T>
ParentPtr<T>& ParentPtr<T>::operator=(const ParentPtr& rhs) {
    if (this != &rhs) m_ptr = rhs.m_ptr;
    return *this;
}

// Linux XP2 template ParentPtr.get
template<class T>
const T* ParentPtr<T>::get() const { return m_ptr; }

// Linux XP2 template ParentPtr.edit
template<class T>
T* ParentPtr<T>::edit() { return m_ptr; }

// Linux XP2 template ParentPtr.operator->Const
template<class T>
const T* ParentPtr<T>::operator->() const { return m_ptr; }

// Linux XP2 template ParentPtr.operator->
template<class T>
T* ParentPtr<T>::operator->() { return m_ptr; }

// Linux XP2 template ParentPtr.operator*Const
template<class T>
const T& ParentPtr<T>::operator*() const { return *m_ptr; }

// Linux XP2 template ParentPtr.operator*
template<class T>
T& ParentPtr<T>::operator*() { return *m_ptr; }

// Linux XP2 template ParentPtr.IsNULL
template<class T>
bool ParentPtr<T>::IsNULL() const { return m_ptr == nullptr; }

// Linux XP2 template ParentPtr.operator==
template<class T>
bool ParentPtr<T>::operator==(const ParentPtr& rhs) const { return m_ptr == rhs.m_ptr; }

// Linux XP2 template ParentPtr.operator!=
template<class T>
bool ParentPtr<T>::operator!=(const ParentPtr& rhs) const { return m_ptr != rhs.m_ptr; }

} // namespace GameCore
