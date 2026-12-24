#include "fastdelegate/DelegateMemento.hpp"

// Linux XP2 RVA 0x1fcdb80
fastdelegate::DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}

// Linux XP2 RVA 0x1fcdb90
void fastdelegate::DelegateMemento::clear() {
    m_pthis = nullptr;
    m_pFunction = nullptr;
}
