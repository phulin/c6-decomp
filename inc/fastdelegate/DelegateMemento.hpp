#pragma once

#include "Libraries.hpp"

namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate {

class DelegateMemento {
    using GenericMemFuncType = void (fastdelegate::detail::GenericClass::*)();
protected:
    fastdelegate::detail::GenericClass * m_pthis;
    fastdelegate::DelegateMemento::GenericMemFuncType m_pFunction;
public:
    // XP2 declaration 0x1fcdb80
    DelegateMemento();
    // XP2 declaration 0x1fcdb90
    void clear();
    bool IsEqual(const fastdelegate::DelegateMemento &) const;
    bool IsLess(const fastdelegate::DelegateMemento &) const;
    // XP2 declaration 0x2725c60
    bool operator!() const;
    // XP2 declaration 0x2a53740
    bool empty() const;
    fastdelegate::DelegateMemento & operator=(const fastdelegate::DelegateMemento &);
    bool operator<(const fastdelegate::DelegateMemento &);
    bool operator>(const fastdelegate::DelegateMemento &);
    DelegateMemento(const fastdelegate::DelegateMemento &);
protected:
    // XP2 declaration 0x1fe9ab0
    void SetMementoFrom(const fastdelegate::DelegateMemento & right);
};

} // namespace fastdelegate
