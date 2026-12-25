#include "fastdelegate/DelegateMemento.hpp"

// Linux XP2 RVA 0x1fcdb80
fastdelegate::DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}

// Linux XP2 RVA 0x1fcdb90
void fastdelegate::DelegateMemento::clear() {
    m_pthis = nullptr;
    m_pFunction = nullptr;
}

// Linux XP2 RVA 0x1fe9ab0
void fastdelegate::DelegateMemento::SetMementoFrom(const DelegateMemento& right) {
    m_pFunction = right.m_pFunction;
    m_pthis = right.m_pthis;
}

// Linux XP2 RVA 0x2725c60
bool fastdelegate::DelegateMemento::operator!() const { return !m_pthis && !m_pFunction; }

// Linux XP2 RVA 0x2a53740
bool fastdelegate::DelegateMemento::empty() const { return !m_pthis && !m_pFunction; }
