#pragma once

#include "Libraries.hpp"

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class GenericClass; }

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/DefaultVoidToVoid.hpp"

namespace fastdelegate {

template<class Param1, class RetType>
class FastDelegate1 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1), RetType (*)(Param1), RetType (*)(Param1)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate1::SafeBoolStruct::*;
    FastDelegate1::ClosureType m_Closure;
public:
    // XP2 declaration 0x1fcdb40
    FastDelegate1();
    // XP2 declaration 0x1fe9a60
    // XP2 declaration 0x2425b70
    // XP2 declaration 0x27245a0
    FastDelegate1(const FastDelegate1 & x);
    // XP2 declaration 0x2725650
    void operator=(const FastDelegate1 & x);
    bool operator==(const FastDelegate1 &) const;
    bool operator!=(const FastDelegate1 &) const;
    bool operator<(const FastDelegate1 &) const;
    bool operator>(const FastDelegate1 &) const;
    // XP2 declaration 0x21671f0
    // XP2 declaration 0x2425a60
    // XP2 declaration 0x2706fe0
    // XP2 declaration 0x2d25120
    FastDelegate1(DesiredRetType (* function_to_bind)(Param1));
    void operator=(DesiredRetType (*)(Param1));
    // XP2 declaration 0x216f5a0
    // XP2 declaration 0x2521ca0
    // XP2 declaration 0x2708620
    // XP2 declaration 0x2d25a90
    void bind(DesiredRetType (* function_to_bind)(Param1));
    // XP2 declaration 0x25220d0
    // XP2 declaration 0x2724790
    // XP2 declaration 0x2d25240
    RetType operator()(Param1 p1) const;
    operator FastDelegate1::unspecified_bool_type() const;
    bool operator==(FastDelegate1::StaticFunctionPtr);
    bool operator!=(FastDelegate1::StaticFunctionPtr);
    bool operator!() const;
    // XP2 declaration 0x2724780
    bool empty() const;
    // XP2 declaration 0x1fcdb70
    void clear();
    const fastdelegate::DelegateMemento & GetMemento();
    void SetMemento(const fastdelegate::DelegateMemento &);
private:
    // XP2 declaration 0x216f600
    // XP2 declaration 0x2521d00
    // XP2 declaration 0x2708680
    // XP2 declaration 0x2d25af0
    RetType InvokeStaticFunction(Param1 p1) const;
public:
    // XP2 declaration 0x2bbc350
    // XP2 declaration 0x2c2b5a0
    template<class MethodT0, class MethodT1>
    FastDelegate1(MethodT1 * pthis, DesiredRetType (MethodT0::* function_to_bind)(Param1));
};

} // namespace fastdelegate
