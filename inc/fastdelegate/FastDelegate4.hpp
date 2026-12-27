#pragma once

#include "Libraries.hpp"

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class GenericClass; }

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/DefaultVoidToVoid.hpp"

namespace fastdelegate {

template<class Param1, class Param2, class Param3, class Param4, class RetType>
class FastDelegate4 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2, Param3, Param4);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1, Param2, Param3, Param4), RetType (*)(Param1, Param2, Param3, Param4), RetType (*)(Param1, Param2, Param3, Param4)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate4::SafeBoolStruct::*;
    struct SafeBoolStruct {
        Param1 a_data_pointer_to_this_is_0_on_buggy_compilers;
        FastDelegate4::StaticFunctionPtr m_nonzero;
    };
    FastDelegate4::ClosureType m_Closure;
public:
    // XP2 declaration 0x294a0b0
    FastDelegate4();
    // XP2 declaration 0x294a1b0
    FastDelegate4(const FastDelegate4 & x);
    // XP2 declaration 0x294aaf0
    void operator=(const FastDelegate4 & x);
    bool operator==(const FastDelegate4 &) const;
    bool operator!=(const FastDelegate4 &) const;
    bool operator<(const FastDelegate4 &) const;
    bool operator>(const FastDelegate4 &) const;
    // XP2 declaration 0x2a51df0
    FastDelegate4(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4));
    // XP2 declaration 0x2a52010
    void operator=(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4));
    // XP2 declaration 0x2a52f00
    void bind(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4));
    // XP2 declaration 0x294afc0
    RetType operator()(Param1 p1, Param2 p2, Param3 p3, Param4 p4) const;
    // XP2 declaration 0x294afa0
    operator FastDelegate4::unspecified_bool_type() const;
    bool operator==(FastDelegate4::StaticFunctionPtr);
    // XP2 declaration 0x2a523b0
    bool operator!=(FastDelegate4::StaticFunctionPtr funcptr);
    bool operator!() const;
    // XP2 declaration 0x294b020
    bool empty() const;
    // XP2 declaration 0x294b8a0
    void clear();
    const fastdelegate::DelegateMemento & GetMemento();
    void SetMemento(const fastdelegate::DelegateMemento &);
private:
    // XP2 declaration 0x2a52f60
    RetType InvokeStaticFunction(Param1 p1, Param2 p2, Param3 p3, Param4 p4) const;
public:
    // XP2 declaration 0x294b3d0
    // XP2 declaration 0x2c11070
    // XP2 declaration 0x2cec440
    // XP2 declaration 0x2d09420
    // XP2 declaration 0x2d1df10
    template<class MethodT0, class MethodT1>
    FastDelegate4(MethodT1 * pthis, DesiredRetType (MethodT0::* function_to_bind)(Param1, Param2, Param3, Param4));
};

} // namespace fastdelegate
