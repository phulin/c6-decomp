#pragma once

#include "fastdelegate/FastDelegate5.hpp"
#include "fastdelegate/detail/ClosurePtr.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x2ceeab0
template<class A, class B, class C, class D, class E, class R>
template<class MethodType, class ObjectType>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C, D, E)) {
    MethodType* base = object;
    m_Closure.bindmemfunc(base, method);
}

} // namespace fastdelegate
