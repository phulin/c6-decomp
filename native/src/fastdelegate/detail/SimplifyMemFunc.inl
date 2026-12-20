#pragma once

#include "fastdelegate/detail/SimplifyMemFunc.hpp"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x20536f0
template<int N>
template<class C, class M, class Bound>
GenericClass* SimplifyMemFunc<N>::Convert(C* object, M method, Bound& bound) {
    static_assert(sizeof(M) == sizeof(Bound));
    bound = reinterpret_cast<Bound>(method);
    return reinterpret_cast<GenericClass*>(object);
}

} // namespace fastdelegate::detail
