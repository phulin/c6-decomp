#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace fastdelegate::detail {

template<class OutputClass, class InputClass>
union horrible_union {
    OutputClass  out;
    InputClass in;
};

} // namespace fastdelegate::detail

namespace fastdelegate::detail {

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
