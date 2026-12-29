#pragma once
#include "CivTech/Libs/Types/Types_FastDelegate.h"
inline fastdelegate::DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}
inline void fastdelegate::DelegateMemento::clear() {
    m_pthis = nullptr;
    m_pFunction = nullptr;
}
inline void fastdelegate::DelegateMemento::SetMementoFrom(const DelegateMemento& right) {
    m_pFunction = right.m_pFunction;
    m_pthis = right.m_pthis;
}
inline bool fastdelegate::DelegateMemento::operator!() const { return !m_pthis && !m_pFunction; }
inline bool fastdelegate::DelegateMemento::empty() const { return !m_pthis && !m_pFunction; }
