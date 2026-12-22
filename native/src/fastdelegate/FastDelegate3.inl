#pragma once

#include "fastdelegate/FastDelegate3.hpp"
#include "fastdelegate/detail/ClosurePtr.inl"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x2c67370
template<class To, class From>
To implicit_cast(From value) {
    return value;
}

} // namespace fastdelegate::detail

namespace fastdelegate {

// Linux XP2 RVA 0x2c66c70
template<class A, class B, class C, class R>
template<class MethodType, class ObjectType>
FastDelegate3<A, B, C, R>::FastDelegate3(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}


// Linux XP2 RVA 0x2706fb0
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(DesiredRetType (*function)(A, B, C)) {
    bind(function);
}

// Linux XP2 RVA 0x2724570
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(const FastDelegate3& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

} // namespace fastdelegate
