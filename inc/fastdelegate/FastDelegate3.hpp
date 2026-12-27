#pragma once

#include "Libraries.hpp"

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class GenericClass; }

#include "fastdelegate/detail/ClosurePtr.hpp"
#include "fastdelegate/detail/DefaultVoidToVoid.hpp"

namespace fastdelegate {

template<class Param1, class Param2, class Param3, class RetType>
class FastDelegate3 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2, Param3);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType(fastdelegate::detail::GenericClass::*)(Param1, Param2, Param3), RetType(*)(Param1, Param2, Param3), RetType(*)(Param1, Param2, Param3)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate3::SafeBoolStruct::*;
    FastDelegate3::ClosureType m_Closure;
public:
    FastDelegate3();
    // XP2 declaration 0x2724570
    FastDelegate3(const FastDelegate3 & x);
    // XP2 declaration 0x2725640
    void operator=(const FastDelegate3 & x);
    bool operator==(const FastDelegate3 &) const;
    bool operator!=(const FastDelegate3 &) const;
    bool operator<(const FastDelegate3 &) const;
    bool operator>(const FastDelegate3 &) const;
    // XP2 declaration 0x2706fb0
    FastDelegate3(DesiredRetType (* function_to_bind)(Param1, Param2, Param3));
    void operator=(DesiredRetType (*)(Param1, Param2, Param3));
    // XP2 declaration 0x2708530
    void bind(DesiredRetType (* function_to_bind)(Param1, Param2, Param3));
    // XP2 declaration 0x2724730
    RetType operator()(Param1 p1, Param2 p2, Param3 p3) const;
    operator FastDelegate3::unspecified_bool_type() const;
    bool operator==(FastDelegate3::StaticFunctionPtr);
    bool operator!=(FastDelegate3::StaticFunctionPtr);
    bool operator!() const;
    // XP2 declaration 0x2724720
    bool empty() const;
    void clear();
    const fastdelegate::DelegateMemento & GetMemento();
    void SetMemento(const fastdelegate::DelegateMemento &);
private:
    // XP2 declaration 0x2708590
    RetType InvokeStaticFunction(Param1 p1, Param2 p2, Param3 p3) const;
public:
    // XP2 declaration 0x2c66c70
    template<class MethodT0, class MethodT1>
    FastDelegate3(MethodT1 * pthis, DesiredRetType (MethodT0::* function_to_bind)(Param1, Param2, Param3));
};

} // namespace fastdelegate
