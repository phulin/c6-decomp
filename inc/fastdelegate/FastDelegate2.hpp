#pragma once

#include "Libraries.hpp"

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class GenericClass; }

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/DefaultVoidToVoid.hpp"

namespace fastdelegate {

template<class Param1, class Param2, class RetType>
class FastDelegate2 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1, Param2), RetType (*)(Param1, Param2), RetType (*)(Param1, Param2)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate2::SafeBoolStruct::*;
    FastDelegate2::ClosureType m_Closure;
    struct SafeBoolStruct {
        int a_data_pointer_to_this_is_0_on_buggy_compilers;
        FastDelegate2::StaticFunctionPtr m_nonzero;
    };
public:
    // XP2 declaration 0x2a51f80
    // XP2 declaration 0x2a51fc0
    FastDelegate2();
    // XP2 declaration 0x213cff0
    // XP2 declaration 0x294a270
    FastDelegate2(const FastDelegate2 & x);
    // XP2 declaration 0x294a140
    // XP2 declaration 0x294ab50
    void operator=(const FastDelegate2 & x);
    bool operator==(const FastDelegate2 &) const;
    bool operator!=(const FastDelegate2 &) const;
    bool operator<(const FastDelegate2 &) const;
    bool operator>(const FastDelegate2 &) const;
    // XP2 declaration 0x278a6b0
    // XP2 declaration 0x2a51eb0
    // XP2 declaration 0x2a51f10
    FastDelegate2(DesiredRetType (* function_to_bind)(Param1, Param2));
    // XP2 declaration 0x2a52040
    // XP2 declaration 0x2a52060
    void operator=(DesiredRetType (* function_to_bind)(Param1, Param2));
    // XP2 declaration 0x278b270
    // XP2 declaration 0x2a53200
    // XP2 declaration 0x2a533e0
    void bind(DesiredRetType (* function_to_bind)(Param1, Param2));
    // XP2 declaration 0x2053bc0
    // XP2 declaration 0x2a521a0
    // XP2 declaration 0x2a52460
    RetType operator()(Param1 p1, Param2 p2) const;
    // XP2 declaration 0x2a52180
    // XP2 declaration 0x2a52420
    operator FastDelegate2::unspecified_bool_type() const;
    bool operator==(FastDelegate2::StaticFunctionPtr);
    bool operator!=(FastDelegate2::StaticFunctionPtr);
    bool operator!() const;
    // XP2 declaration 0x2a536f0
    // XP2 declaration 0x2a537a0
    bool empty() const;
    // XP2 declaration 0x2a534e0
    // XP2 declaration 0x2a53500
    void clear();
    const fastdelegate::DelegateMemento & GetMemento();
    void SetMemento(const fastdelegate::DelegateMemento &);
private:
    // XP2 declaration 0x278b2d0
    // XP2 declaration 0x2a53260
    // XP2 declaration 0x2a53440
    RetType InvokeStaticFunction(Param1 p1, Param2 p2) const;
public:
    // XP2 declaration 0x2053670
    // XP2 declaration 0x294b650
    // XP2 declaration 0x294b6c0
    // XP2 declaration 0x2c111d0
    // XP2 declaration 0x2c11240
    template<class MethodT0, class MethodT1>
    FastDelegate2(MethodT1 * pthis, DesiredRetType (MethodT0::* function_to_bind)(Param1, Param2));
};

} // namespace fastdelegate
