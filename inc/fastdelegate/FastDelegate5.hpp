#pragma once

#include "Libraries.hpp"

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class GenericClass; }

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/DefaultVoidToVoid.hpp"

namespace fastdelegate {

template<class Param1, class Param2, class Param3, class Param4, class Param5, class RetType>
class FastDelegate5 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType >::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2, Param3, Param4, Param5);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1, Param2, Param3, Param4, Param5), RetType (*)(Param1, Param2, Param3, Param4, Param5), RetType (*)(Param1, Param2, Param3, Param4, Param5)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate5::SafeBoolStruct::*;
    struct SafeBoolStruct {
        Param2 a_data_pointer_to_this_is_0_on_buggy_compilers;
        FastDelegate5::StaticFunctionPtr m_nonzero;
    };
    FastDelegate5::ClosureType m_Closure;
public:
    // XP2 declaration 0x2949c40
    // XP2 declaration 0x2a51f40
    // XP2 declaration 0x2a51f60
    // XP2 declaration 0x2a51fa0
    FastDelegate5();
    // XP2 declaration 0x294a210
    // XP2 declaration 0x294a240
    FastDelegate5(const FastDelegate5 & x);
    // XP2 declaration 0x294ab20
    // XP2 declaration 0x294ab30
    // XP2 declaration 0x294ab70
    // XP2 declaration 0x294af70
    void operator=(const FastDelegate5 & x);
    bool operator==(const FastDelegate5 &) const;
    bool operator!=(const FastDelegate5 &) const;
    bool operator<(const FastDelegate5 &) const;
    bool operator>(const FastDelegate5 &) const;
    // XP2 declaration 0x2a51e20
    // XP2 declaration 0x2a51e50
    // XP2 declaration 0x2a51e80
    // XP2 declaration 0x2a51ee0
    FastDelegate5(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4, Param5));
    // XP2 declaration 0x294ab00
    // XP2 declaration 0x2a52020
    // XP2 declaration 0x2a52030
    // XP2 declaration 0x2a52050
    void operator=(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4, Param5));
    // XP2 declaration 0x294b450
    // XP2 declaration 0x2a52ff0
    // XP2 declaration 0x2a53100
    // XP2 declaration 0x2a532e0
    void bind(DesiredRetType (* function_to_bind)(Param1, Param2, Param3, Param4, Param5));
    // XP2 declaration 0x2a522b0
    // XP2 declaration 0x2a524b0
    // XP2 declaration 0x2a52990
    // XP2 declaration 0x2a52a20
    RetType operator()(Param1 p1, Param2 p2, Param3 p3, Param4 p4, Param5 p5) const;
    // XP2 declaration 0x2a52440
    operator FastDelegate5::unspecified_bool_type() const;
    // XP2 declaration 0x2a522a0
    bool operator==(FastDelegate5::StaticFunctionPtr funcptr);
    bool operator!=(FastDelegate5::StaticFunctionPtr);
    bool operator!() const;
    // XP2 declaration 0x2a52980
    // XP2 declaration 0x2a52a10
    // XP2 declaration 0x2a537b0
    bool empty() const;
    // XP2 declaration 0x294b890
    // XP2 declaration 0x2a534c0
    // XP2 declaration 0x2a534d0
    // XP2 declaration 0x2a534f0
    void clear();
    const fastdelegate::DelegateMemento & GetMemento();
    void SetMemento(const fastdelegate::DelegateMemento &);
private:
    // XP2 declaration 0x294b4b0
    // XP2 declaration 0x2a53050
    // XP2 declaration 0x2a53160
    // XP2 declaration 0x2a53340
    RetType InvokeStaticFunction(Param1 p1, Param2 p2, Param3 p3, Param4 p4, Param5 p5) const;
public:
    // XP2 declaration 0x294b560
    // XP2 declaration 0x294b5e0
    // XP2 declaration 0x294b740
    // XP2 declaration 0x2c110f0
    // XP2 declaration 0x2c11160
    // XP2 declaration 0x2c112b0
    // XP2 declaration 0x2cec4c0
    // XP2 declaration 0x2ceeab0
    // XP2 declaration 0x2d094a0
    // XP2 declaration 0x2d1df90
    template<class MethodT0, class MethodT1>
    FastDelegate5(MethodT1 * pthis, DesiredRetType (MethodT0::* function_to_bind)(Param1, Param2, Param3, Param4, Param5));
};

} // namespace fastdelegate
