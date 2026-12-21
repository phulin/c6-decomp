#pragma once

#include "fastdelegate/FastDelegate2.inl"

namespace fastdelegate {

// Linux XP2 RVA 0x203b980
template<class MethodType, class ObjectType, class A, class B, class R>
FastDelegate2<A, B, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B)) {
    return FastDelegate2<A, B, R>(object, method);
}

} // namespace fastdelegate
