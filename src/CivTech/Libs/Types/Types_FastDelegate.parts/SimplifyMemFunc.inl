#pragma once

#include "CivTech/Libs/Types/Types_FastDelegate.h"

namespace fastdelegate::detail {

// Linux XP2 RVA 0x20536f0
template<class M, class Bound, class C>
__forceinline GenericClass* C6Convert(std::integral_constant<int, 8>, C* object, M method, Bound& bound) {
    bound = reinterpret_cast<Bound>(method);
    return reinterpret_cast<GenericClass*>(object);
}

#ifdef _MSC_VER
// FastDelegate.h: a member pointer that also carries a displacement. A probe with
// the same displacement returns the adjusted object.
class GenericClass {};
struct MicrosoftVirtualMFP {
    void (GenericClass::*codeptr)();
    int delta;
    int vtable_index;
};
struct GenericVirtualClass : virtual public GenericClass {
    typedef GenericVirtualClass* (GenericVirtualClass::*ProbePtrType)();
    GenericVirtualClass* GetThis() { return this; }
};
template<class M, class Bound, class C>
inline GenericClass* C6Convert(std::integral_constant<int, 16>, C* object, M method, Bound& bound) {
    union {
        M func;
        GenericClass* (C::*ProbeFunc)();
        MicrosoftVirtualMFP s;
    } u;
    u.func = method;
    bound = reinterpret_cast<Bound>(u.s.codeptr);
    union {
        GenericVirtualClass::ProbePtrType virtfunc;
        MicrosoftVirtualMFP s;
    } u2;
    u2.virtfunc = &GenericVirtualClass::GetThis;
    u.s.codeptr = u2.s.codeptr;
    return (object->*u.ProbeFunc)();
}
#endif

template<int N>
template<class C, class M, class Bound>
GenericClass* SimplifyMemFunc<N>::Convert(C* object, M method, Bound& bound) {
    C6_ASSERT(sizeof(M) == sizeof(Bound));
    return C6Convert(std::integral_constant<int, (sizeof(M) == sizeof(Bound) ? 8 : 16)>(), object, method, bound);
}

} // namespace fastdelegate::detail
