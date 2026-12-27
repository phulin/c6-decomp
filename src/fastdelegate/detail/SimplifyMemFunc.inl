#pragma once

#include "fastdelegate/detail/SimplifyMemFunc.hpp"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x20536f0
template<class M, class Bound, class C>
__forceinline GenericClass* C6Convert(std::integral_constant<int, 8>, C* object, M method, Bound& bound) {
    bound = reinterpret_cast<Bound>(method);
    return reinterpret_cast<GenericClass*>(object);
}
template<class M, class Bound, class C>
__forceinline GenericClass* C6Convert(std::integral_constant<int, 16>, C* object, M method, Bound& bound) {
    union { M m; struct { Bound b; int delta; } s; } u;
    u.m = method; bound = u.s.b;
    return reinterpret_cast<GenericClass*>(reinterpret_cast<char*>(object) + u.s.delta);
}

template<int N>
template<class C, class M, class Bound>
GenericClass* SimplifyMemFunc<N>::Convert(C* object, M method, Bound& bound) {
    C6_ASSERT(sizeof(M) == sizeof(Bound));
    return C6Convert(std::integral_constant<int, (sizeof(M) > 8 ? 16 : 8)>(), object, method, bound);
}

} // namespace fastdelegate::detail
