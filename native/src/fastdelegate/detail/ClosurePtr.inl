#pragma once

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/SimplifyMemFunc.inl"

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

} // namespace fastdelegate::detail
