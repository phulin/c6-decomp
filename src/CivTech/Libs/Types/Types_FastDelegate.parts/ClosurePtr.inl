#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/SimplifyMemFunc.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/HorribleCast.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/DelegateMemento.auto.inl"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x20536c0
template<class M, class S, class U>
template<class C, class F>
void ClosurePtr<M, S, U>::bindmemfunc(C* object, F method) {
    m_pthis = SimplifyMemFunc<sizeof(F)>::Convert(object, method, m_pFunction);
}

// Linux XP2 RVA 0x2053c30
template<class M, class S, class U>
GenericClass* ClosurePtr<M, S, U>::GetClosureThis() const { return m_pthis; }

// Linux XP2 RVA 0x2053c40
template<class M, class S, class U>
M ClosurePtr<M, S, U>::GetClosureMemPtr() const { return reinterpret_cast<M>(m_pFunction); }

// Linux XP2 RVA 0x1fe9aa0
template<class M, class S, class U>
template<class Parent>
void ClosurePtr<M, S, U>::CopyFrom(Parent*, const DelegateMemento& right) { SetMementoFrom(right); }

// Linux XP2 RVA 0x216f5c0
template<class M, class S, class U>
template<class Parent, class Invoker>
void ClosurePtr<M, S, U>::bindstaticfunc(Parent* parent, Invoker invoker, S function) {
    if (!function) {
        m_pFunction = nullptr;
    } else {
        bindmemfunc(parent, invoker);
    }
    // The invoker's this is the function pointer itself.
    m_pthis = horrible_cast<GenericClass*>(function);
}

// Linux XP2 RVA 0x216f650
template<class M, class S, class U>
S ClosurePtr<M, S, U>::GetStaticFunction() const { return horrible_cast<U>(this); }

// Linux XP2 RVA 0x2a53720
template<class M, class S, class U>
bool ClosurePtr<M, S, U>::IsEqualToStaticFuncPtr(S function) {
    if (!function) return empty();
    return function == GetStaticFunction();
}

} // namespace fastdelegate::detail
