#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace fastdelegate::detail {

template<class OutputClass, class InputClass>
union horrible_union {
    OutputClass  out;
    InputClass in;
};

template<class T>
struct DefaultVoidToVoid {
    using type = T;
};

} // namespace fastdelegate::detail

namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate::detail {

template<int N>
struct SimplifyMemFunc {
    // XP2 declaration 0x20536f0
    // XP2 declaration 0x216f640
    // XP2 declaration 0x2521d40
    // XP2 declaration 0x27085e0
    // XP2 declaration 0x27086c0
    // XP2 declaration 0x278b320
    // XP2 declaration 0x294b440
    // XP2 declaration 0x294b530
    // XP2 declaration 0x294b5d0
    // XP2 declaration 0x294b640
    // XP2 declaration 0x294b6b0
    // XP2 declaration 0x294b730
    // XP2 declaration 0x294b7b0
    // XP2 declaration 0x2a52fc0
    // XP2 declaration 0x2a530d0
    // XP2 declaration 0x2a531d0
    // XP2 declaration 0x2a532b0
    // XP2 declaration 0x2a533b0
    // XP2 declaration 0x2a53490
    // XP2 declaration 0x2bc0e50
    // XP2 declaration 0x2c110e0
    // XP2 declaration 0x2c11150
    // XP2 declaration 0x2c111c0
    // XP2 declaration 0x2c11230
    // XP2 declaration 0x2c112a0
    // XP2 declaration 0x2c11310
    // XP2 declaration 0x2c40890
    // XP2 declaration 0x2c67380
    // XP2 declaration 0x2cec4b0
    // XP2 declaration 0x2cec520
    // XP2 declaration 0x2ceeb20
    // XP2 declaration 0x2d09490
    // XP2 declaration 0x2d09500
    // XP2 declaration 0x2d1df80
    // XP2 declaration 0x2d1dff0
    // XP2 declaration 0x2d25b30
    template<class MethodT0, class MethodT1, class MethodT2>
    static fastdelegate::detail::GenericClass * Convert(MethodT0 * pthis, MethodT1 function_to_bind, MethodT2 &bound_func);
};

} // namespace fastdelegate::detail

namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate {

class DelegateMemento {
    using GenericMemFuncType = void (fastdelegate::detail::GenericClass::*)();
protected:
    fastdelegate::detail::GenericClass * m_pthis;
    fastdelegate::DelegateMemento::GenericMemFuncType m_pFunction;
public:
    // XP2 declaration 0x1fcdb80
    DelegateMemento();
    // XP2 declaration 0x1fcdb90
    void clear();
    bool IsEqual(const fastdelegate::DelegateMemento &) const;
    bool IsLess(const fastdelegate::DelegateMemento &) const;
    // XP2 declaration 0x2725c60
    bool operator!() const;
    // XP2 declaration 0x2a53740
    bool empty() const;
    fastdelegate::DelegateMemento & operator=(const fastdelegate::DelegateMemento &);
    bool operator<(const fastdelegate::DelegateMemento &);
    bool operator>(const fastdelegate::DelegateMemento &);
    DelegateMemento(const fastdelegate::DelegateMemento &);
protected:
    // XP2 declaration 0x1fe9ab0
    void SetMementoFrom(const fastdelegate::DelegateMemento & right);
};

} // namespace fastdelegate

namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate::detail {

template<class GenericMemFunc, class StaticFuncPtr, class UnvoidStaticFuncPtr>
class ClosurePtr : public fastdelegate::DelegateMemento {
public:
    // XP2 declaration 0x2053c30
    // XP2 declaration 0x2522110
    // XP2 declaration 0x2725c80
    // XP2 declaration 0x2725ca0
    // XP2 declaration 0x294b030
    // XP2 declaration 0x2a529f0
    // XP2 declaration 0x2a52aa0
    // XP2 declaration 0x2a53700
    // XP2 declaration 0x2a53760
    // XP2 declaration 0x2a537c0
    // XP2 declaration 0x2a537e0
    // XP2 declaration 0x2d261e0
    fastdelegate::detail::GenericClass * GetClosureThis() const;
    // XP2 declaration 0x2053c40
    // XP2 declaration 0x2522120
    // XP2 declaration 0x2725c90
    // XP2 declaration 0x2725cb0
    // XP2 declaration 0x294b040
    // XP2 declaration 0x2a52a00
    // XP2 declaration 0x2a52ab0
    // XP2 declaration 0x2a53710
    // XP2 declaration 0x2a53770
    // XP2 declaration 0x2a537d0
    // XP2 declaration 0x2a537f0
    // XP2 declaration 0x2d261f0
    GenericMemFunc GetClosureMemPtr() const;
    // XP2 declaration 0x216f650
    // XP2 declaration 0x2521d50
    // XP2 declaration 0x27085f0
    // XP2 declaration 0x27086d0
    // XP2 declaration 0x278b330
    // XP2 declaration 0x294b540
    // XP2 declaration 0x2a52fd0
    // XP2 declaration 0x2a530e0
    // XP2 declaration 0x2a531e0
    // XP2 declaration 0x2a532c0
    // XP2 declaration 0x2a533c0
    // XP2 declaration 0x2a534a0
    // XP2 declaration 0x2d25b40
    StaticFuncPtr  GetStaticFunction() const;
    // XP2 declaration 0x2a53720
    // XP2 declaration 0x2a53780
    bool IsEqualToStaticFuncPtr(StaticFuncPtr  funcptr);
    // XP2 declaration 0x20536c0
    // XP2 declaration 0x216f610
    // XP2 declaration 0x2521d10
    // XP2 declaration 0x27085b0
    // XP2 declaration 0x2708690
    // XP2 declaration 0x278b2f0
    // XP2 declaration 0x294b410
    // XP2 declaration 0x294b500
    // XP2 declaration 0x294b5b0
    // XP2 declaration 0x294b620
    // XP2 declaration 0x294b690
    // XP2 declaration 0x294b710
    // XP2 declaration 0x294b790
    // XP2 declaration 0x2a52f90
    // XP2 declaration 0x2a530a0
    // XP2 declaration 0x2a531a0
    // XP2 declaration 0x2a53280
    // XP2 declaration 0x2a53380
    // XP2 declaration 0x2a53460
    // XP2 declaration 0x2bc0e20
    // XP2 declaration 0x2c110b0
    // XP2 declaration 0x2c11130
    // XP2 declaration 0x2c111a0
    // XP2 declaration 0x2c11210
    // XP2 declaration 0x2c11280
    // XP2 declaration 0x2c112f0
    // XP2 declaration 0x2c40860
    // XP2 declaration 0x2c67350
    // XP2 declaration 0x2cec480
    // XP2 declaration 0x2cec500
    // XP2 declaration 0x2ceeaf0
    // XP2 declaration 0x2d09460
    // XP2 declaration 0x2d094e0
    // XP2 declaration 0x2d1df50
    // XP2 declaration 0x2d1dfd0
    // XP2 declaration 0x2d25b00
    template<class MethodT0, class MethodT1>
    void bindmemfunc(MethodT0 * pthis, MethodT1 function_to_bind);
    // XP2 declaration 0x1fe9aa0
    // XP2 declaration 0x2140970
    // XP2 declaration 0x2521d70
    // XP2 declaration 0x2724a50
    // XP2 declaration 0x2724a60
    // XP2 declaration 0x294af80
    // XP2 declaration 0x294b080
    // XP2 declaration 0x294b0a0
    // XP2 declaration 0x294b0c0
    // XP2 declaration 0x294b0d0
    // XP2 declaration 0x294b0e0
    // XP2 declaration 0x294b100
    template<class MethodT0>
    void CopyFrom(MethodT0 *, const fastdelegate::DelegateMemento & right);
    // XP2 declaration 0x216f5c0
    // XP2 declaration 0x2521cc0
    // XP2 declaration 0x2708550
    // XP2 declaration 0x2708640
    // XP2 declaration 0x278b290
    // XP2 declaration 0x294b470
    // XP2 declaration 0x2a52f20
    // XP2 declaration 0x2a53010
    // XP2 declaration 0x2a53120
    // XP2 declaration 0x2a53220
    // XP2 declaration 0x2a53300
    // XP2 declaration 0x2a53400
    // XP2 declaration 0x2d25ab0
    template<class MethodT0, class MethodT1>
    void bindstaticfunc(MethodT0 * pParent, MethodT1 static_function_invoker, StaticFuncPtr function_to_bind);
};

} // namespace fastdelegate::detail

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate {

template<class Param1, class RetType>
class FastDelegate1 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1), RetType (*)(Param1), RetType (*)(Param1)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate1::SafeBoolStruct::*;
    ClosureType m_Closure;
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
    operator unspecified_bool_type() const;
    bool operator==(StaticFunctionPtr);
    bool operator!=(StaticFunctionPtr);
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

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate {

template<class Param1, class Param2, class RetType>
class FastDelegate2 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType (fastdelegate::detail::GenericClass::*)(Param1, Param2), RetType (*)(Param1, Param2), RetType (*)(Param1, Param2)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate2::SafeBoolStruct::*;
    ClosureType m_Closure;
    struct SafeBoolStruct {
        int a_data_pointer_to_this_is_0_on_buggy_compilers;
        StaticFunctionPtr m_nonzero;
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
    operator unspecified_bool_type() const;
    bool operator==(StaticFunctionPtr);
    bool operator!=(StaticFunctionPtr);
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

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class __single_inheritance GenericClass; }

namespace fastdelegate {

template<class Param1, class Param2, class Param3, class RetType>
class FastDelegate3 {
    struct SafeBoolStruct;
    using DesiredRetType = typename fastdelegate::detail::DefaultVoidToVoid<RetType>::type;
    using StaticFunctionPtr = DesiredRetType (*)(Param1, Param2, Param3);
    using ClosureType = fastdelegate::detail::ClosurePtr<RetType(fastdelegate::detail::GenericClass::*)(Param1, Param2, Param3), RetType(*)(Param1, Param2, Param3), RetType(*)(Param1, Param2, Param3)>;
    using unspecified_bool_type = StaticFunctionPtr FastDelegate3::SafeBoolStruct::*;
    ClosureType m_Closure;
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
    operator unspecified_bool_type() const;
    bool operator==(StaticFunctionPtr);
    bool operator!=(StaticFunctionPtr);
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

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class __single_inheritance GenericClass; }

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
        StaticFunctionPtr m_nonzero;
    };
    ClosureType m_Closure;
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
    operator unspecified_bool_type() const;
    bool operator==(StaticFunctionPtr);
    // XP2 declaration 0x2a523b0
    bool operator!=(StaticFunctionPtr funcptr);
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

namespace fastdelegate { class DelegateMemento; }
namespace fastdelegate::detail { class __single_inheritance GenericClass; }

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
        StaticFunctionPtr m_nonzero;
    };
    ClosureType m_Closure;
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
    operator unspecified_bool_type() const;
    // XP2 declaration 0x2a522a0
    bool operator==(StaticFunctionPtr funcptr);
    bool operator!=(StaticFunctionPtr);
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

namespace fastdelegate::detail {

// Linux XP2 RVA 0x2c67370
template<class To, class From>
To implicit_cast(From value) {
    return value;
}

// Linux XP2 RVA 0x216f630
template<class Out, class In>
Out horrible_cast(const In input) {
    horrible_union<Out, In> u;
    u.in = input;
    return u.out;
}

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

inline fastdelegate::DelegateMemento::DelegateMemento() : m_pthis(nullptr), m_pFunction(nullptr) {}
inline void fastdelegate::DelegateMemento::clear() {
    m_pthis = nullptr;
    m_pFunction = nullptr;
}
inline void fastdelegate::DelegateMemento::SetMementoFrom(const DelegateMemento& right) {
    m_pFunction = right.m_pFunction;
    m_pthis = right.m_pthis;
}
inline bool fastdelegate::DelegateMemento::operator!() const { return !m_pthis && !m_pFunction; }
inline bool fastdelegate::DelegateMemento::empty() const { return !m_pthis && !m_pFunction; }

namespace fastdelegate::detail {

// Linux XP2 RVA 0x20536c0
template<class M, class S, class U>
template<class C, class F>
void ClosurePtr<M, S, U>::bindmemfunc(C* object, F method) {
    m_pthis = SimplifyMemFunc<sizeof(F)>::Convert(object, method, m_pFunction);
}

// Linux XP2 RVA 0x2053c30
template<class M, class S, class U>
GenericClass* ClosurePtr<M, S, U>::GetClosureThis() const { return m_pthis; }

// Linux XP2 RVA 0x2053c40
template<class M, class S, class U>
M ClosurePtr<M, S, U>::GetClosureMemPtr() const { return reinterpret_cast<M>(m_pFunction); }

// Linux XP2 RVA 0x1fe9aa0
template<class M, class S, class U>
template<class Parent>
void ClosurePtr<M, S, U>::CopyFrom(Parent*, const DelegateMemento& right) { SetMementoFrom(right); }

// Linux XP2 RVA 0x216f5c0
template<class M, class S, class U>
template<class Parent, class Invoker>
void ClosurePtr<M, S, U>::bindstaticfunc(Parent* parent, Invoker invoker, S function) {
    if (!function) {
        m_pFunction = nullptr;
    } else {
        bindmemfunc(parent, invoker);
    }
    // The invoker's this is the function pointer itself.
    m_pthis = horrible_cast<GenericClass*>(function);
}

// Linux XP2 RVA 0x216f650
template<class M, class S, class U>
S ClosurePtr<M, S, U>::GetStaticFunction() const { return horrible_cast<U>(this); }

// Linux XP2 RVA 0x2a53720
template<class M, class S, class U>
bool ClosurePtr<M, S, U>::IsEqualToStaticFuncPtr(S function) {
    if (!function) return empty();
    return function == GetStaticFunction();
}

} // namespace fastdelegate::detail

namespace fastdelegate {

// Linux XP2 RVA 0x1fcdb40
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1() {
    clear();
}

// Linux XP2 RVA 0x1fcdb70
template<class A, class R>
void FastDelegate1<A, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x2706fe0
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1(DesiredRetType (*function)(A)) {
    bind(function);
}

// Linux XP2 RVA 0x27245a0
template<class A, class R>
FastDelegate1<A, R>::FastDelegate1(const FastDelegate1& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2bbc350
template<class A, class R>
template<class MethodType, class ObjectType>
FastDelegate1<A, R>::FastDelegate1(ObjectType* object, DesiredRetType (MethodType::*method)(A)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x2725650
template<class A, class R>
void FastDelegate1<A, R>::operator=(const FastDelegate1& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x216f5a0
template<class A, class R>
void FastDelegate1<A, R>::bind(DesiredRetType (*function)(A)) {
    m_Closure.bindstaticfunc(this, &FastDelegate1::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x25220d0
template<class A, class R>
R FastDelegate1<A, R>::operator()(A first) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first);
}

// Linux XP2 RVA 0x2724780
template<class A, class R>
bool FastDelegate1<A, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x216f600
template<class A, class R>
R FastDelegate1<A, R>::InvokeStaticFunction(A first) const {
    return (*m_Closure.GetStaticFunction())(first);
}

// Linux XP2 RVA 0x2a51fc0
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2() {
    clear();
}

// Linux XP2 RVA 0x2a53500
template<class A, class B, class R>
void FastDelegate2<A, B, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a270
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2(const FastDelegate2& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51f10
template<class A, class B, class R>
FastDelegate2<A, B, R>::FastDelegate2(DesiredRetType (*function)(A, B)) {
    bind(function);
}

// Linux XP2 RVA 0x2053670
template<class A, class B, class R>
template<class C, class D>
FastDelegate2<A, B, R>::FastDelegate2(D* object, DesiredRetType (C::*method)(A, B)) {
    m_Closure.bindmemfunc(detail::implicit_cast<C*>(object), method);
}

// Linux XP2 RVA 0x2053bc0
template<class A, class B, class R>
R FastDelegate2<A, B, R>::operator()(A first, B second) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second);
}

// Linux XP2 RVA 0x294a140
template<class A, class B, class R>
void FastDelegate2<A, B, R>::operator=(const FastDelegate2& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a52040
template<class A, class B, class R>
void FastDelegate2<A, B, R>::operator=(DesiredRetType (*function)(A, B)) {
    bind(function);
}

// Linux XP2 RVA 0x278b270
template<class A, class B, class R>
void FastDelegate2<A, B, R>::bind(DesiredRetType (*function)(A, B)) {
    m_Closure.bindstaticfunc(this, &FastDelegate2::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2a52180
template<class A, class B, class R>
FastDelegate2<A, B, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a536f0
template<class A, class B, class R>
bool FastDelegate2<A, B, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x278b2d0
template<class A, class B, class R>
R FastDelegate2<A, B, R>::InvokeStaticFunction(A first, B second) const {
    return (*m_Closure.GetStaticFunction())(first, second);
}

// Linux XP2 RVA 0x2c66c70
template<class A, class B, class C, class R>
template<class MethodType, class ObjectType>
FastDelegate3<A, B, C, R>::FastDelegate3(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x2706fb0
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(DesiredRetType (*function)(A, B, C)) {
    bind(function);
}

// Linux XP2 RVA 0x2724570
template<class A, class B, class C, class R>
FastDelegate3<A, B, C, R>::FastDelegate3(const FastDelegate3& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2725640
template<class A, class B, class C, class R>
void FastDelegate3<A, B, C, R>::operator=(const FastDelegate3& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2708530
template<class A, class B, class C, class R>
void FastDelegate3<A, B, C, R>::bind(DesiredRetType (*function)(A, B, C)) {
    m_Closure.bindstaticfunc(this, &FastDelegate3::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2724730
template<class A, class B, class C, class R>
R FastDelegate3<A, B, C, R>::operator()(A first, B second, C third) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third);
}

// Linux XP2 RVA 0x2724720
template<class A, class B, class C, class R>
bool FastDelegate3<A, B, C, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x2708590
template<class A, class B, class C, class R>
R FastDelegate3<A, B, C, R>::InvokeStaticFunction(A first, B second, C third) const {
    return (*m_Closure.GetStaticFunction())(first, second, third);
}

// Linux XP2 RVA 0x294a0b0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4() {
    clear();
}

// Linux XP2 RVA 0x294b8a0
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a1b0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4(const FastDelegate4& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51df0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::FastDelegate4(DesiredRetType (*function)(A, B, C, D)) {
    bind(function);
}

// Linux XP2 RVA 0x294b3d0
template<class A, class B, class C, class D, class R>
template<class X, class Y>
FastDelegate4<A, B, C, D, R>::FastDelegate4(Y* object, DesiredRetType (X::*method)(A, B, C, D)) {
    m_Closure.bindmemfunc(detail::implicit_cast<X*>(object), method);
}

// Linux XP2 RVA 0x294aaf0
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::operator=(const FastDelegate4& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a52010
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::operator=(DesiredRetType (*function)(A, B, C, D)) {
    bind(function);
}

// Linux XP2 RVA 0x2a52f00
template<class A, class B, class C, class D, class R>
void FastDelegate4<A, B, C, D, R>::bind(DesiredRetType (*function)(A, B, C, D)) {
    m_Closure.bindstaticfunc(this, &FastDelegate4::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x294afc0
template<class A, class B, class C, class D, class R>
R FastDelegate4<A, B, C, D, R>::operator()(A first, B second, C third, D fourth) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third, fourth);
}

// Linux XP2 RVA 0x294afa0
template<class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a523b0
template<class A, class B, class C, class D, class R>
bool FastDelegate4<A, B, C, D, R>::operator!=(StaticFunctionPtr function) {
    return !m_Closure.IsEqualToStaticFuncPtr(function);
}

// Linux XP2 RVA 0x294b020
template<class A, class B, class C, class D, class R>
bool FastDelegate4<A, B, C, D, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x2a52f60
template<class A, class B, class C, class D, class R>
R FastDelegate4<A, B, C, D, R>::InvokeStaticFunction(A first, B second, C third, D fourth) const {
    return (*m_Closure.GetStaticFunction())(first, second, third, fourth);
}

// Linux XP2 RVA 0x2a51f60
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5() {
    clear();
}

// Linux XP2 RVA 0x2a534d0
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::clear() {
    m_Closure.clear();
}

// Linux XP2 RVA 0x294a240
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(const FastDelegate5& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x2a51e80
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(DesiredRetType (*function)(A, B, C, D, E)) {
    bind(function);
}

// Linux XP2 RVA 0x2ceeab0
template<class A, class B, class C, class D, class E, class R>
template<class MethodType, class ObjectType>
FastDelegate5<A, B, C, D, E, R>::FastDelegate5(ObjectType* object, DesiredRetType (MethodType::*method)(A, B, C, D, E)) {
    m_Closure.bindmemfunc(detail::implicit_cast<MethodType*>(object), method);
}

// Linux XP2 RVA 0x294ab20
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::operator=(const FastDelegate5& other) {
    m_Closure.CopyFrom(this, other.m_Closure);
}

// Linux XP2 RVA 0x294ab00
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::operator=(DesiredRetType (*function)(A, B, C, D, E)) {
    bind(function);
}

// Linux XP2 RVA 0x294b450
template<class A, class B, class C, class D, class E, class R>
void FastDelegate5<A, B, C, D, E, R>::bind(DesiredRetType (*function)(A, B, C, D, E)) {
    m_Closure.bindstaticfunc(this, &FastDelegate5::InvokeStaticFunction, function);
}

// Linux XP2 RVA 0x2a522b0
template<class A, class B, class C, class D, class E, class R>
R FastDelegate5<A, B, C, D, E, R>::operator()(A first, B second, C third, D fourth, E fifth) const {
    return (m_Closure.GetClosureThis()->*m_Closure.GetClosureMemPtr())(first, second, third, fourth, fifth);
}

// Linux XP2 RVA 0x2a52440
template<class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R>::operator unspecified_bool_type() const {
    return empty() ? nullptr : &SafeBoolStruct::m_nonzero;
}

// Linux XP2 RVA 0x2a522a0
template<class A, class B, class C, class D, class E, class R>
bool FastDelegate5<A, B, C, D, E, R>::operator==(StaticFunctionPtr function) {
    return m_Closure.IsEqualToStaticFuncPtr(function);
}

// Linux XP2 RVA 0x2a52980
template<class A, class B, class C, class D, class E, class R>
bool FastDelegate5<A, B, C, D, E, R>::empty() const {
    return !m_Closure;
}

// Linux XP2 RVA 0x294b4b0
template<class A, class B, class C, class D, class E, class R>
R FastDelegate5<A, B, C, D, E, R>::InvokeStaticFunction(A first, B second, C third, D fourth, E fifth) const {
    return (*m_Closure.GetStaticFunction())(first, second, third, fourth, fifth);
}

// Linux XP2 RVA 0x203b980
template<class MethodType, class ObjectType, class A, class B, class R>
FastDelegate2<A, B, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B)) {
    return FastDelegate2<A, B, R>(object, method);
}

// Linux XP2 RVA 0x2ceeaa0
template<class MethodType, class ObjectType, class A, class B, class C, class D, class E, class R>
FastDelegate5<A, B, C, D, E, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B, C, D, E)) {
    return FastDelegate5<A, B, C, D, E, R>(object, method);
}

// Linux XP2 RVA 0x2cec410
template<class MethodType, class ObjectType, class A, class B, class C, class D, class R>
FastDelegate4<A, B, C, D, R> MakeDelegate(ObjectType* object, R (MethodType::*method)(A, B, C, D)) {
    return FastDelegate4<A, B, C, D, R>(object, method);
}

} // namespace fastdelegate
