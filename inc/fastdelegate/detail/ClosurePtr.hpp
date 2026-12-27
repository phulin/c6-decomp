#pragma once

#include "Libraries.hpp"

namespace fastdelegate::detail { class __single_inheritance GenericClass; }

#include "fastdelegate/DelegateMemento.hpp"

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
